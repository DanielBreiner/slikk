// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
// One project at a time, as a file: the phone or computer as the FM-1's shelf (research/07-firmware/phone-companion.md,
// "phone as external memory"). A project (slot A..D, ids 2..5) names patterns of the pool every project shares (64,
// ids 16..31 four a chunk, DESIGN.md "Patterns, lists and the song"), so a project file carries its record and the
// patterns it names. Over the complete backup's commands (EDITOR_PROTOCOL.md "v7: full backup"), no firmware change:
//   exportProject: LIST, the slot and the chunks of its patterns read;
//   importProject: LIST, every project and chunk read; each pattern of the file onto a free pool id (one the same in
//     the pool already: that one, as the device's own migration does), the record's entries and clips renamed to them
//     and its hash made again; the chunks written first, the slot last, so a failure leaves unused patterns, never a
//     project naming patterns it hasn't got;
//   removeProject: the slot emptied, then the patterns nothing else names (another slot, the music now) emptied.
// Free: a pattern that is empty (its record's version 0) and that nothing names. The music now (id 0) counts as
// naming its patterns. Not in a project file: user sounds, user samples, settings (they stay on the unit).
import { BACKUP_CMD, bkU32, bkR32, bkPack, bkUnpack, bkCrc, bkManifest } from "./fm1backup.js";

export const PROJECT_FILE = "slikk-project";
const CHUNK = 256, NPAT = 64, PER = 4, REC = 888, CHUNK_LEN = PER * REC, NTRK = 6, NENT = 16, NAME_LEN = 12;
const SCENES = 82, NCLIP = 96, CLIPB = 8;
const MAGIC = { 0x534B4635: "SKF5", 0x534B4634: "SKF4", 0x534B4633: "SKF3", 0x534B4632: "SKF2" };
const SIZE = { SKF5: 3072, SKF4: 2560, SKF3: 2048, SKF2: 1280 };
const u32 = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
const put32 = (b, o, v) => { b[o] = v & 255; b[o + 1] = v >>> 8 & 255; b[o + 2] = v >>> 16 & 255; b[o + 3] = v >>> 24; };
const b64 = (bytes) => { let s = ""; for (const x of bytes) s += String.fromCharCode(x); return btoa(s); };
const unb64 = (s) => Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
const chunkOf = (id) => 16 + (id >> 2);
const patUsed = (rec) => rec[0] >= 1 && rec[0] <= 3;     // (bank.c bk_ver: versions 1..3; 0 empty)
const sameBytes = (a, b) => a.length === b.length && a.every((x, i) => x === b[i]);

/* project.c proj_hash: FNV-1a */
export function projHash(b, n) {
  let s = 0x811c9dc5;
  for (let i = 0; i < n; i++) s = Math.imul(s ^ b[i], 16777619) >>> 0;
  return s;
}

/* a project record (SKF2 .. SKF5) -> its format, name and every place naming a pattern ({off, id, plus}: entries
 * store id + 1, clips the id); null when it isn't one of them or its hash is wrong (project.c proj_unpack4/2,
 * proj_slot_refs) */
export function projectRefs(b) {
  if (!b || b.length < 16) return null;
  const fmt = MAGIC[u32(b, 0)];
  if (!fmt || u32(b, 4) !== SIZE[fmt] || b.length !== SIZE[fmt] || u32(b, b.length - 4) !== projHash(b, b.length - 4)) return null;
  const refs = [];
  let off, w;
  const nt = fmt === "SKF2" ? 4 : NTRK;
  if (fmt === "SKF3" || fmt === "SKF2") {
    const np = b[66];
    if (np < 8 || np > 191) return null;
    off = 68 + nt * (np + 2); w = 2;
  } else {
    if (b[8] < 1 || b[8] > (fmt === "SKF5" ? 1 : 3)) return null;
    off = 10; w = fmt === "SKF5" ? 1 : b[8] === 1 ? 4 : 5;
  }
  for (let i = 0; i < nt * NENT; i++) {
    const v = b[off + i * w];
    if (v >= 1 && v <= NPAT) refs.push({ off: off + i * w, id: v - 1, plus: 1 });   // (SKF4's REST and others: past 64)
  }
  if (fmt === "SKF5") {
    const at = 10 + NTRK * NENT + NTRK + SCENES + 2, n = Math.min(b[at], NCLIP);
    for (let i = 0; i < n; i++) {
      const o = at + 1 + i * CLIPB + 4;
      if (b[o] < NPAT) refs.push({ off: o, id: b[o], plus: 0 });
    }
  }
  const nm = b.subarray(b.length - 4 - NAME_LEN, b.length - 4);
  const name = String.fromCharCode(...nm.subarray(0, nm.indexOf(0) < 0 ? NAME_LEN : nm.indexOf(0))).trim();
  return { fmt, refs, name, ids: [...new Set(refs.map((r) => r.id))].sort((x, y) => x - y) };
}

function check(rc) {
  if (rc) throw new Error(({ 1: "The FM-1 refused the request", 2: "The FM-1 found the data invalid", 3: "Stop playback first",
    4: "Flash write failed", 5: "The FM-1 dropped the session: try again" })[rc] || `FM-1 error ${rc}`);
}
async function readObjects(request, ids, onProgress) {
  const manifest = bkManifest(await request([BACKUP_CMD.LIST, []], { timeout: 3000, retries: 0 }));
  if (manifest.length !== 29) throw new Error("This needs Slikk or Skiff firmware with the pattern pool");
  const byId = new Map(manifest.map((o) => [o.id, o])), out = new Map();
  const want = ids.filter((id) => byId.get(id).size);
  const total = want.reduce((n, id) => n + byId.get(id).size, 0);
  let done = 0;
  for (const id of ids) {
    const o = byId.get(id), bytes = new Uint8Array(o.size);
    for (let off = 0; off < o.size; off += CHUNK) {
      const size = Math.min(CHUNK, o.size - off);
      const a = await request([BACKUP_CMD.GET, [id, ...bkU32(off), size & 127, size >>> 7]], { timeout: 1000, retries: 1 });
      check(a[1]);
      if (a[0] !== id || bkR32(a, 2) !== off || (a[7] | a[8] << 7) !== size) throw new Error("Unexpected reply from the FM-1");
      bytes.set(bkUnpack(a.slice(9), size), off);
      done += size; onProgress(done, total);
    }
    if (bkCrc(bytes) !== o.crc) throw new Error("The FM-1 changed while reading. Try again while stopped.");
    out.set(id, bytes);
  }
  return out;
}
async function writeObject(request, id, bytes) {
  const ask = (args) => request([BACKUP_CMD.PUT, args], { timeout: 4000, retries: 0 });
  const put = async (args) => { const a = await ask(args); check(a[2]); };
  await put([0, id, ...bkU32(bytes.length), ...bkU32(bytes.length ? bkCrc(bytes) : 0)]);
  try {
    for (let off = 0; off < bytes.length; off += CHUNK) await put([1, id, ...bkU32(off), ...bkPack(bytes.subarray(off, off + CHUNK))]);
    await put([2, id]);
  } catch (e) { await ask([3, id]).catch(() => {}); throw e; }
}
const recOf = (chunks, id) => {
  const c = chunks.get(chunkOf(id));
  return c && c.length ? c.subarray((id & 3) * REC, (id & 3) * REC + REC) : new Uint8Array(REC);
};

/* slot 0..3 -> a project file (an object for JSON); null when the slot is empty */
export async function exportProject(request, slot, firmware = "", onProgress = () => {}) {
  const id = 2 + (slot & 3);
  const proj = (await readObjects(request, [id], () => {})).get(id);
  if (!proj.length) return null;
  const r = projectRefs(proj);
  if (!r || r.fmt === "SKF2") throw new Error("This slot holds an old format (OLD FORMAT on the FM-1): restore a backup to convert it first");
  const chunks = await readObjects(request, [...new Set(r.ids.map(chunkOf))], onProgress);
  return {
    format: PROJECT_FILE, version: 1, firmware, created: new Date().toISOString(), slot: "ABCD"[slot & 3], name: r.name,
    project: { size: proj.length, crc: bkCrc(proj), data: b64(proj) },
    patterns: r.ids.map((p) => { const rec = recOf(chunks, p); return { id: p, data: patUsed(rec) ? b64(rec) : null }; }),
  };
}

/* a project file (text or object) -> {project bytes, refs, patterns: Map id -> record or null}, every byte checked */
export function readProjectFile(file) {
  if (typeof file === "string") file = JSON.parse(file);
  if (!file || file.format !== PROJECT_FILE || file.version !== 1 || !file.project || !Array.isArray(file.patterns))
    throw new Error("Not a Slikk project file");
  const proj = unb64(file.project.data);
  if (proj.length !== file.project.size || bkCrc(proj) !== file.project.crc) throw new Error("Project file checksum mismatch");
  const r = projectRefs(proj);
  if (!r || r.fmt === "SKF2") throw new Error("Not a project this firmware reads");
  const patterns = new Map();
  for (const p of file.patterns) {
    if (!p || !Number.isInteger(p.id) || p.id < 0 || p.id >= NPAT || patterns.has(p.id)) throw new Error("Invalid pattern in project file");
    const rec = p.data == null ? null : unb64(p.data);
    if (rec && (rec.length !== REC || !patUsed(rec))) throw new Error("Invalid pattern in project file");
    patterns.set(p.id, rec);
  }
  if (r.ids.some((p) => !patterns.has(p))) throw new Error("The project file is missing patterns");
  return { file, proj, refs: r, patterns, name: r.name };
}

/* what is on the unit: the projects (ids 0, 2..5), the chunks, and which pattern ids each names */
async function readUnit(request, onProgress) {   // (onProgress(done, total) for the reads)
  const objs = await readObjects(request, [0, 2, 3, 4, 5, ...Array.from({ length: 16 }, (_, i) => 16 + i)], onProgress);
  const names = new Map();                                  // object id -> Set of pattern ids
  for (const id of [0, 2, 3, 4, 5]) {
    const b = objs.get(id);
    if (!b.length) continue;
    const r = projectRefs(b);                               // (an older format, SKF1 or FUN*: its steps its own)
    names.set(id, new Set(r ? r.ids : []));
  }
  const chunks = new Map([...objs].filter(([id]) => id >= 16));
  return { objs, names, chunks };
}

/* the project file into slot 0..3 (replacing what is there). Returns {placed, shared, name} */
export async function importProject(request, fileOrParsed, slot, onProgress = () => {}) {
  const f = fileOrParsed.proj ? fileOrParsed : readProjectFile(fileOrParsed);
  const target = 2 + (slot & 3);
  const unit = await readUnit(request, (d, t) => onProgress(d / 2, t));
  const named = new Set();
  for (const [id, s] of unit.names) if (id !== target) for (const p of s) named.add(p);
  const music = unit.names.get(0) || new Set();
  const live = new Set([...music].map(chunkOf));           // (chunks the music plays from: written last resort)
  const chunks = new Map([...unit.chunks].map(([id, b]) => [id, b.length ? b.slice() : new Uint8Array(CHUNK_LEN)]));
  const rec = (p) => chunks.get(chunkOf(p)).subarray((p & 3) * REC, (p & 3) * REC + REC);
  const free = [], before = [];
  for (let p = 0; p < NPAT; p++) if (!patUsed(rec(p)) && !named.has(p)) free.push(p); else if (patUsed(rec(p))) before.push(p);
  free.sort((a, b) => live.has(chunkOf(a)) - live.has(chunkOf(b)) || a - b);
  const map = new Map(), dirty = new Set();
  let shared = 0;
  for (const p of f.refs.ids) {
    const src = f.patterns.get(p);
    let to = -1;
    if (src) to = before.find((q) => sameBytes(rec(q), src)) ?? -1;   // (the pool's own, not one this import placed)
    if (to >= 0) { shared++; map.set(p, to); continue; }
    if (!free.length) {
      const need = f.refs.ids.length - map.size;
      throw new Error(`Not enough free patterns on the FM-1: ${need} more needed. Free some (SAVE › PATTERNS › DELETE UNUSED, or remove a project) and try again`);
    }
    to = free.shift();
    map.set(p, to);
    if (src) { rec(to).set(src); dirty.add(chunkOf(to)); }
  }
  const proj = f.proj.slice();
  for (const r of f.refs.refs) proj[r.off] = map.get(r.id) + r.plus;
  put32(proj, proj.length - 4, projHash(proj, proj.length - 4));
  const writes = [...dirty].sort((a, b) => a - b);
  for (const [i, id] of writes.entries()) {                 // (the patterns first, the project naming them last)
    await writeObject(request, id, chunks.get(id));
    onProgress(0.5 + (i + 1) / (writes.length + 1) / 2, 1);
  }
  await writeObject(request, target, proj);
  onProgress(1, 1);
  return { placed: map.size - shared, shared, name: f.name };
}

/* slot 0..3 emptied on the unit, and the patterns only it named emptied too. Returns {freed, kept}: kept, the
 * patterns it named that the music now or another slot still names */
export async function removeProject(request, slot, onProgress = () => {}) {
  const target = 2 + (slot & 3);
  const unit = await readUnit(request, onProgress);
  const mine = unit.names.get(target);
  if (!mine) return { freed: 0, kept: 0 };
  const others = new Set();
  for (const [id, s] of unit.names) if (id !== target) for (const p of s) others.add(p);
  const gone = [...mine].filter((p) => !others.has(p));
  await writeObject(request, target, new Uint8Array(0));
  const dirty = new Map();
  for (const p of gone) {
    const id = chunkOf(p), c = unit.chunks.get(id);
    if (!c.length) continue;
    const b = dirty.get(id) || c.slice();
    b.fill(0, (p & 3) * REC, (p & 3) * REC + REC);
    dirty.set(id, b);
  }
  for (const [id, b] of dirty)
    await writeObject(request, id, [0, 1, 2, 3].some((k) => patUsed(b.subarray(k * REC))) ? b : new Uint8Array(0));
  return { freed: gone.length, kept: mine.size - gone.length };
}
