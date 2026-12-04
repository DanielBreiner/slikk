// Composing prototype: model C (research/04-composing/03-interactions.md) on the drawn FM-1.
// Not firmware: a sketch to try the song screens, the gestures and perform-and-capture with real playback.
import * as M from "./model.js";
import * as S from "./synth.js";

const { B, EN, WHITE, BLACK, ROW1, ROW2, KNOBS } = window.PANEL;
const STORE = "skiff-composing-proto";
const T = M.TRACKS;
const C = { bg: "#0c0c0c", surf: "#1e1e1e", lane: "#151515", text: "#ffffff", mid: "#b8b8b8", dim: "#555555", line: "#333333", ink: "#0c0c0c", rec: "#ff3b30" };

// ------------------------------------------------------------------ state
let P = load() || M.exampleProject();
const st = {
  view: "song",               // song | section | part | captured
  cur: 0, selA: null, track: 0, partId: null, oct: 0,
  rec: false, perfLock: false, loop: false,
  playing: false, mode: "song", secId: null, rep: 0, step: 0, queued: null, jump: null, perfSec: null,
  mutes: [0, 0, 0, 0, 0, 0].map(() => false), mutesNext: [0, 0, 0, 0, 0, 0].map(() => false),
  capture: false, capLog: [], captured: null,
  dirty: false, toast: null, pick: null, clip: null, undo: [], lastEdit: null,
  count: 0,
};
const held = new Map();                 // button bit -> {t, used}
const keysDown = new Map();             // key -> {voice, rec}
let timeline = [], nextT = 0;

function load() { try { return JSON.parse(localStorage.getItem(STORE)); } catch { return null; } }
function saveProject() {
  try { localStorage.setItem(STORE, JSON.stringify(P)); } catch { /* private mode */ }
  st.dirty = false;
  toast("SAVED");
}
function setProject(p) { stopPlay(true); P = p; st.cur = 0; st.selA = null; st.view = "song"; st.undo = []; st.dirty = false; st.captured = null; }

// ------------------------------------------------------------------ helpers
const secById = (id) => P.song.find((s) => s.id === id);
const curSec = () => P.song[Math.min(st.cur, P.song.length - 1)];
const onPlus = () => st.cur >= P.song.length;
const perfShown = () => held.has(B.ARP) || st.perfLock;
const stepDur = () => 60 / P.bpm / 4;
const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
function toast(text, ms = 1600) { st.toast = { text, until: performance.now() + ms }; }
function edited() { st.dirty = true; }
function pushUndo(key) {
  // a run of turns of the same knob on the same thing is one undo
  const t = performance.now();
  if (key && st.lastEdit && st.lastEdit.key === key && t - st.lastEdit.t < 1500) { st.lastEdit.t = t; return; }
  st.lastEdit = key ? { key, t } : null;
  st.undo.push(JSON.stringify({ song: P.song, parts: P.parts, nextId: P.nextId }));
  if (st.undo.length > 40) st.undo.shift();
}
function undo() {
  const u = st.undo.pop();
  if (!u) { toast("NOTHING TO UNDO"); return; }
  Object.assign(P, JSON.parse(u));
  st.cur = clamp(st.cur, 0, P.song.length);
  st.lastEdit = null;
  edited();
  toast("UNDONE");
}
function selRange() {
  const last = P.song.length - 1;
  if (last < 0) return null;
  const a = clamp(st.selA ?? st.cur, 0, last), b = clamp(st.cur, 0, last);
  return [Math.min(a, b), Math.max(a, b)];
}
const rangeName = ([a, b]) => a === b ? P.song[a].name : `${P.song[a].name}–${P.song[b].name}`;

// ------------------------------------------------------------------ playback
function startPlay(secId, mode) {
  S.start();
  if (!secId) { if (!P.song.length) return; secId = P.song[0].id; }
  Object.assign(st, { playing: true, mode, secId, rep: 0, step: 0, queued: null, jump: null });
  nextT = S.now() + 0.08;
  timeline = [];
  passStart();
}
function stopPlay(quiet) {
  if (!st.playing && quiet) return;
  st.playing = false;
  st.queued = st.jump = null;
  for (let i = 0; i < 6; i++) st.mutes[i] = st.mutesNext[i];
  if (!quiet && st.capLog.length) {
    const rows = [];
    for (const e of st.capLog) {
      const key = e.secId + ":" + e.mutes.map(Number).join("");
      const last = rows[rows.length - 1];
      if (last && last.key === key) last.rep++;
      else rows.push({ key, secId: e.secId, mutes: e.mutes, rep: 1 });
    }
    st.captured = rows;
    st.capLog = [];
    st.capture = false;
    st.view = "captured";
  }
}
function passStart() {
  for (let i = 0; i < 6; i++) st.mutes[i] = st.mutesNext[i];
  if (st.capture) st.capLog.push({ secId: st.secId, mutes: [...st.mutes] });
}
function playStep(t) {
  const sec = secById(st.secId);
  if (!sec) { stopPlay(); return; }
  timeline.push({ t, secId: st.secId, rep: st.rep, step: st.step });
  if (timeline.length > 64) timeline.shift();
  const sd = stepDur();
  sec.cells.forEach((cell, tr) => {
    if (st.mutes[tr]) return;
    const ca = M.cellAt(P, sec, cell, st.step);
    if (!ca) return;
    for (const n of ca.part.notes) if (n.s === ca.step) S.note(tr, n.p, t, n.l * sd * 0.92, n.v);
    for (const n of ca.part.ghost) if (n.s === ca.step) S.note(tr, n.p, t, n.l * sd * 0.92, n.v * 0.85);
  });
}
function advance() {
  st.step++;
  if (st.jump != null && st.step % M.STEPS_PER_BAR === 0) {
    Object.assign(st, { secId: st.jump, jump: null, rep: 0, step: 0 });
    passStart();
    return true;
  }
  const sec = secById(st.secId);
  if (!sec) return false;
  if (st.step < M.secSteps(P, sec)) return true;
  st.step = 0;
  if (st.queued != null) { Object.assign(st, { secId: st.queued, queued: null, mode: "live", rep: 0 }); }
  else if (st.mode === "live" || st.loop) st.rep = st.loop ? 0 : st.rep + 1;
  else {
    st.rep++;
    if (st.rep >= sec.rep) {
      const i = P.song.indexOf(sec) + 1;
      if (i >= P.song.length) return false;           // the song's end
      Object.assign(st, { secId: P.song[i].id, rep: 0 });
    }
  }
  passStart();
  return true;
}
function tick() {
  if (!st.playing) return;
  while (nextT < S.now() + 0.12) {
    playStep(nextT);
    if (!st.playing) return;
    if (!advance()) { const end = nextT + stepDur(); setTimeout(() => stopPlay(), Math.max(0, (end - S.now()) * 1000)); st.playing = false; return; }
    nextT += stepDur();
  }
}
setInterval(tick, 20);
// what is sounding now (the scheduled step whose time has come)
function nowPos() {
  if (!st.playing && !timeline.length) return null;
  const t = S.now();
  let e = null;
  for (const x of timeline) if (x.t <= t) e = x;
  if (!e || !st.playing && t - e.t > stepDur() * 2) return null;
  return { ...e, frac: (t - e.t) / stepDur() };
}

// ------------------------------------------------------------------ actions
function goHome() {
  if (st.view === "captured") { toast("OCT+ KEEP · OCT− DISCARD"); return; }
  st.view = "song";
}
function playToggle() {
  if (st.playing) { stopPlay(); return; }
  if (perfShown()) { startPlay(st.perfSec || curSec()?.id, "live"); return; }
  if (st.view === "part") { startPlay(curSec()?.id, "live"); return; }   // a part loops in its section
  startPlay(onPlus() ? null : curSec()?.id, "song");
}
function jumpHere() {
  const s = curSec();
  if (!s) return;
  if (!st.playing) { startPlay(s.id, "song"); return; }
  st.jump = s.id;
  toast(`TO ${s.name} ON THE NEXT BAR`);
}
function fromTop() { stopPlay(true); startPlay(null, "song"); }

function setCell(sec, tr, partId) {
  const c = sec.cells[tr];
  if (!partId) sec.cells[tr] = null;
  else sec.cells[tr] = { part: partId, end: c?.end ?? null, endBars: c?.endBars ?? 1 };
  edited();
}
function pickItems(tr) {
  const sec = onPlus() ? null : curSec(), cell = sec?.cells[tr];
  const items = [null, ...M.partsOf(P, tr).map((p) => p.id), "NEW"];
  if (cell) items.push("COPY");
  return items;
}
function turnPart(n) {
  if (st.view === "part" || st.view === "captured") return;
  if (onPlus()) {
    pushUndo();
    const s = M.newSection(P);
    P.song.push(s);
    edited();
    toast(`NEW SECTION ${s.name}`);
  }
  const sec = curSec(), tr = st.track, items = pickItems(tr);
  const curId = sec.cells[tr]?.part ?? null;
  const same = st.pick && st.pick.track === tr && st.pick.secId === sec.id;
  let idx = same ? st.pick.idx : items.indexOf(curId);
  idx = clamp(idx + n, 0, items.length - 1);
  const it = items[idx];
  st.pick = { track: tr, secId: sec.id, idx, items, until: performance.now() + 1400, pending: null, orig: same ? st.pick.orig : curId };
  if (it === "NEW" || it === "COPY") { st.pick.pending = it; return; }
  if (it !== curId) { pushUndo(`part:${sec.id}:${tr}`); setCell(sec, tr, it); }
}
function confirmPick() {
  const { pending, track } = st.pick, sec = secById(st.pick.secId);
  pushUndo();
  let part;
  if (pending === "NEW") part = M.newPart(P, track, Math.min(16, M.secBars(P, sec)));
  else part = M.copyPart(P, P.parts[sec.cells[track].part]);
  setCell(sec, track, part.id);
  st.pick = null;
  toast(pending === "NEW" ? `NEW PART ${part.name}` : `COPY: ${part.name}`);
}
function pendingName() {
  if (!st.pick?.pending) return "";
  if (st.pick.pending === "NEW") return M.partName(P, st.pick.track);
  const sec = secById(st.pick.secId);
  return M.copyName(P, P.parts[sec.cells[st.pick.track].part].name);
}
function turnBars(n) {
  const sec = curSec();
  if (!sec || onPlus()) return;
  pushUndo(`bars:${sec.id}`);
  let v = sec.bars || M.autoBars(P, sec);
  v += n;
  sec.bars = v < 1 ? 0 : Math.min(64, v);
  if (sec.bars === M.autoBars(P, sec) && n < 0) sec.bars = 0;
  edited();
}
function turnRep(n) {
  const sec = curSec();
  if (!sec || onPlus()) return;
  pushUndo(`rep:${sec.id}`);
  sec.rep = clamp(sec.rep + n, 1, 16);
  edited();
}
function turnEnding(n) {
  const sec = curSec(), tr = st.track, cell = sec?.cells[tr];
  if (!cell) { toast("EMPTY: PICK A PART FIRST"); return; }
  const items = [null, ...M.partsOf(P, tr).map((p) => p.id)];
  const idx = clamp(items.indexOf(cell.end) + n, 0, items.length - 1);
  pushUndo(`end:${sec.id}:${tr}`);
  cell.end = items[idx];
  edited();
}
function turnEndBars(n) {
  const sec = curSec(), cell = sec?.cells[st.track];
  if (!cell?.end) return;
  pushUndo(`endb:${sec.id}`);
  cell.endBars = clamp(cell.endBars + n, 1, Math.max(1, Math.min(4, M.secBars(P, sec) - 1)));
  edited();
}
function copySel() {
  const r = selRange();
  if (!r) return;
  st.clip = M.clone(P.song.slice(r[0], r[1] + 1));
  toast(`COPIED ${rangeName(r)}`);
}
function paste() {
  if (!st.clip?.length) { toast("COPY FIRST: HOME + OCT−"); return; }
  pushUndo();
  const at = onPlus() ? P.song.length : (selRange()?.[1] ?? -1) + 1;
  const secs = st.clip.map((s) => ({ ...M.clone(s), id: P.nextId++ }));
  P.song.splice(at, 0, ...secs);
  st.cur = at; st.selA = secs.length > 1 ? at + secs.length - 1 : null;
  edited();
  toast(`PASTED ${secs.map((s) => s.name).join(" ")}`);
}
function deleteSel() {
  const r = selRange();
  if (!r || onPlus()) return;
  pushUndo();
  const name = rangeName(r);
  P.song.splice(r[0], r[1] - r[0] + 1);
  st.cur = clamp(r[0], 0, P.song.length); st.selA = null;
  edited();
  toast(`DELETED ${name}`);
}
function moveSel(n) {
  const r = selRange();
  if (!r || onPlus()) return;
  const [a, b] = r;
  if (a + n < 0 || b + n >= P.song.length) return;
  pushUndo("move");
  const part = P.song.splice(a, b - a + 1);
  P.song.splice(a + n, 0, ...part);
  st.cur += n;
  if (st.selA != null) st.selA += n;
  edited();
}
function openPart() {
  if (st.view === "part") { toast("NOTES, FEEL, PATTERN: AS TODAY"); return; }
  const cell = onPlus() ? null : curSec()?.cells[st.track];
  if (!cell) { toast("EMPTY: TURN K1 FOR A PART"); return; }
  st.partId = cell.part;
  st.view = "part";
}
function take() {
  const ps = Object.values(P.parts).filter((p) => p.ghost.length);
  if (!ps.length) { toast("NOTHING TO KEEP: JAM WHILE IT PLAYS"); return; }
  pushUndo();
  let n = 0;
  for (const p of ps) { p.notes.push(...p.ghost); n += p.ghost.length; p.ghost = []; }
  edited();
  toast(`TAKE KEPT · ${n} NOTES`);
}
function dropTake() {
  let n = 0;
  for (const p of Object.values(P.parts)) { n += p.ghost.length; p.ghost = []; }
  toast(n ? `DROPPED ${n} NOTES` : "NOTHING TO DROP");
}
function keepCapture() {
  pushUndo();
  const out = [];
  for (const r of st.captured) {
    const src = secById(r.secId);
    if (!src) continue;
    const s = { ...M.clone(src), id: P.nextId++, rep: r.rep };
    if (r.mutes.some(Boolean)) { s.cells = s.cells.map((c, i) => (r.mutes[i] ? null : c)); s.name = src.name + "'"; }
    out.push(s);
  }
  P.song = out;
  clearMutes();                                   // the mutes are in the kept sections now
  st.captured = null; st.view = "song"; st.cur = 0; st.selA = null;
  edited();
  toast("KEPT AS THE SONG · HOLD SAVE: UNDO");
}
function clearMutes() { for (let i = 0; i < 6; i++) st.mutes[i] = st.mutesNext[i] = false; }
function launch(wi) {
  const s = P.song[wi];
  if (!s) { toast("NO SECTION ON THIS KEY"); return; }
  st.cur = wi;
  if (st.playing) st.queued = s.id;
  else st.perfSec = s.id;
}
function toggleMute(tr) {
  st.mutesNext[tr] = !st.mutesNext[tr];
  if (!st.playing) st.mutes[tr] = st.mutesNext[tr];
}

// ------------------------------------------------------------------ recording and jamming
function keyMidi(k, tr) {
  if (T[tr].drum) {
    const wi = WHITE.indexOf(k);
    return M.DRUMS[(wi >= 0 ? wi : BLACK.indexOf(k)) % M.DRUMS.length];
  }
  return 53 + k + 12 * (T[tr].oct + st.oct);
}
// where a note played now lands: the part sounding on this track (or the part shown on PART), and its step
function recTarget(tr) {
  const pos = nowPos();
  if (!st.playing || !pos) return null;
  const sec = secById(pos.secId);
  if (!sec) return null;
  const secLen = M.secSteps(P, sec);
  let s = (pos.step + Math.round(pos.frac)) % secLen;
  if (st.view === "part") {
    const part = P.parts[st.partId];
    return part && part.track === tr ? { part, step: s % (part.bars * 16) } : null;
  }
  let ca = M.cellAt(P, sec, sec.cells[tr], s);
  if (!ca && st.rec) {
    const part = M.newPart(P, tr, Math.min(16, M.secBars(P, sec)));
    setCell(sec, tr, part.id);
    toast(`NEW PART ${part.name}`);
    ca = M.cellAt(P, sec, sec.cells[tr], s);
  }
  return ca ? { part: ca.part, step: ca.step } : null;
}
function keyDown(k) {
  S.start();
  if (perfShown()) {
    const wi = WHITE.indexOf(k), bi = BLACK.indexOf(k);
    if (wi >= 0) launch(wi);
    else if (bi >= 0 && bi < 6) toggleMute(bi);
    return;
  }
  const tr = st.view === "part" ? P.parts[st.partId].track : st.track;
  const midi = keyMidi(k, tr);
  const voice = S.keyOn(tr, midi);
  const tgt = recTarget(tr);
  keysDown.set(k, { voice, tgt, midi, t0: S.now(), tr });
  if (tgt && T[tr].drum) commit(keysDown.get(k), 1);
}
function keyUp(k) {
  const d = keysDown.get(k);
  keysDown.delete(k);
  if (!d) return;
  d.voice?.stop(S.now());
  if (d.tgt && !T[d.tr].drum) commit(d, Math.max(1, Math.round((S.now() - d.t0) / stepDur())));
}
function commit(d, len) {
  const n = { s: d.tgt.step, l: Math.min(len, d.tgt.part.bars * 16), p: d.midi, v: 100 };
  if (st.rec) { d.tgt.part.notes.push(n); edited(); }
  else d.tgt.part.ghost.push(n);
}

// ------------------------------------------------------------------ input dispatch (the unit's controls)
function down(bit) {
  st.count++;
  S.start();
  held.set(bit, { t: performance.now(), used: false });
  const shift = bit !== B.HOME && held.has(B.HOME);
  if (shift) held.get(B.HOME).used = true;
  const name = Object.keys(B).find((k) => B[k] === bit);
  switch (bit) {
    case B.HOME: break;
    case B.SAVE:
      if (shift) { take(); held.get(B.SAVE).used = true; }
      else setTimeout(() => { const h = held.get(B.SAVE); if (h && !h.used) { h.used = true; undo(); } }, 450);
      break;
    case B.PLAY:
      if (st.view === "captured") break;
      if (shift) jumpHere();
      else if (held.has(B.GLO)) { held.get(B.GLO).used = true; fromTop(); }
      else playToggle();
      break;
    case B.REC:
      if (shift) dropTake();
      else if (perfShown()) {
        st.capture = !st.capture;
        if (st.capture) { st.capLog = []; toast(st.playing ? "CAPTURING FROM THE NEXT SECTION" : "CAPTURE: PRESS PLAY"); }
        else toast("CAPTURE OFF: STOP TO SEE IT");
        if (held.has(B.ARP)) held.get(B.ARP).used = true;
      } else { st.rec = !st.rec; if (st.rec) pushUndo(); }
      break;
    case B["OCT-"]:
      if (shift) copySel();
      else if (st.view === "captured") { st.captured = null; st.view = "song"; clearMutes(); toast("DISCARDED"); }
      else if (st.pick?.pending) { const s = secById(st.pick.secId); if (s) setCell(s, st.pick.track, st.pick.orig); st.pick = null; toast("CANCELLED"); }
      else { st.oct = clamp(st.oct - 1, -3, 3); toast(`OCTAVE ${st.oct > 0 ? "+" : ""}${st.oct}`, 900); }
      break;
    case B["OCT+"]:
      if (shift) paste();
      else if (st.view === "captured") keepCapture();
      else if (st.pick?.pending) confirmPick();
      else { st.oct = clamp(st.oct + 1, -3, 3); toast(`OCTAVE ${st.oct > 0 ? "+" : ""}${st.oct}`, 900); }
      break;
    case B.EDIT: if (shift) deleteSel(); break;
    case B.ARP: if (shift) { st.perfLock = !st.perfLock; held.get(B.ARP).used = true; } break;
    case B.SEQ: if (st.view !== "captured") openPart(); break;
    case B.GLO: break;
    default: toast(`${name}: NOT IN THIS PROTOTYPE`);
  }
}
function up(bit) {
  const h = held.get(bit);
  held.delete(bit);
  if (!h) return;
  const dur = performance.now() - h.t;
  if (bit === B.HOME && !h.used) { if (dur < 350) goHome(); else toast("MENU: NOT IN THIS PROTOTYPE", 900); }
  if (bit === B.SAVE && !h.used && dur < 450) saveProject();
  if (bit === B.EDIT && !h.used) toast("EDIT PAGES: NOT IN THIS PROTOTYPE");
  if (bit === B.GLO && !h.used) toast("GLO PAGES: NOT IN THIS PROTOTYPE");
}
function turn(role, n) {
  st.count += Math.abs(n);
  const shift = held.has(B.HOME);
  if (role === EN.SELECT) {
    if (held.has(B.GLO)) { held.get(B.GLO).used = true; P.bpm = clamp(P.bpm + n, 40, 240); edited(); toast(`TEMPO ${P.bpm}`, 900); return; }
    if (perfShown()) { toast("LAUNCH: AT THE SECTION'S END (ONLY, HERE)"); return; }
    if (st.view === "song" && n > 0 && !onPlus()) st.view = "section";
    else if (st.view === "section" && n < 0) st.view = "song";
    return;
  }
  if (st.view === "captured") return;
  if (role === EN.ALGORITHM) { if (st.view !== "part") { st.track = clamp(st.track + n, 0, 5); st.pick = null; } return; }
  if (role === EN.PRESETS) {
    if (st.view === "part" || perfShown()) return;
    if (shift) { held.get(B.HOME).used = true; if (st.selA == null) st.selA = st.cur; st.cur = clamp(st.cur + n, 0, P.song.length - 1); return; }
    if (held.has(B.EDIT)) { held.get(B.EDIT).used = true; moveSel(n); return; }
    st.selA = null; st.pick = null;
    st.cur = clamp(st.cur + n, 0, P.song.length);
    if (onPlus() && st.view === "section") st.view = "song";
    return;
  }
  if (perfShown()) return;
  const k = role - EN["KNOB 1"];
  if (st.view === "part") {
    if (k === 0) { const p = P.parts[st.partId]; pushUndo(`len:${p.id}`); p.bars = clamp(p.bars + n, 1, 16); edited(); }
    return;
  }
  if (k === 0) turnPart(n);
  else if (k === 1) st.view === "section" ? turnEnding(n) : turnBars(n);
  else if (k === 2) st.view === "section" ? turnEndBars(n) : turnRep(n);
  else if (k === 3) { st.loop = n > 0; toast(st.loop ? "LOOP ON: THIS SECTION ROUND AND ROUND" : "LOOP OFF", 1100); }
}

// ------------------------------------------------------------------ drawing (the 240 x 240 screen, drawn at 2x)
const cv = document.getElementById("screen"), g = cv.getContext("2d");
g.scale(2, 2);
function font(w, s) { g.font = `${w} ${s}px BC, "Barlow Condensed", sans-serif`; }
function text(x, y, s, o = {}) {
  font(o.w || 500, o.s || 13);
  g.fillStyle = o.f || C.text;
  g.textAlign = o.a || "left";
  g.fillText(s, x, y);
}
function tw(s, w, sz) { font(w, sz); return g.measureText(s).width; }
function fill(x, y, w, h, c) { g.fillStyle = c; g.fillRect(x, y, w, h); }
function stroke(x, y, w, h, c, lw = 1, dash) {
  g.save(); g.strokeStyle = c; g.lineWidth = lw; if (dash) g.setLineDash(dash);
  g.strokeRect(x + lw / 2, y + lw / 2, w - lw, h - lw); g.restore();
}
function mixc(hex, t) {
  const n = parseInt(hex.slice(1), 16), b = 12, m = (v) => Math.round(b + (v - b) * t);
  return `rgb(${m((n >> 16) & 255)},${m((n >> 8) & 255)},${m(n & 255)})`;
}

function header(title) {
  fill(0, 0, 240, 24, C.bg);
  const rec = st.rec || st.capture;
  if (rec) { g.fillStyle = C.rec; g.beginPath(); g.arc(11, 12, 6, 0, 7); g.fill(); }
  else if (st.playing) { g.fillStyle = C.text; g.beginPath(); g.moveTo(6, 6); g.lineTo(6, 18); g.lineTo(16, 12); g.fill(); }
  else fill(6, 6, 11, 12, C.text);
  let pos = "";
  const np0 = nowPos(), np = np0 && secById(np0.secId) ? np0 : null, s = np ? secById(np.secId) : curSec();
  if (np && s) pos = `${s.name} ${Math.floor(np.step / 16) + 1}/${M.secBars(P, s)}`;
  else if (onPlus()) pos = "+";
  else if (s) pos = `${s.name} 1/${M.secBars(P, s)}`;
  text(22, 19, pos, { w: 700, s: 18 });
  const bx = Math.max(84, 26 + tw(pos, 700, 18) + 8);
  text(bx, 19, String(P.bpm), { w: 700, s: 18 });
  text(bx + tw(String(P.bpm), 700, 18) + 3, 19, "BPM", { s: 12, f: C.mid });
  text(212, 19, title, { s: 13, a: "right" });
  if (st.dirty) stroke(220, 8, 12, 12, C.text, 1.5); else fill(220, 8, 12, 12, C.text);
}
function cards(list) {
  list.forEach((c, i) => {
    const x = i * 61, on = c && c[2];
    fill(x, 28, 57, 44, on ? C.text : C.surf);
    if (!c) return;
    text(x + 4, 41, c[0], { s: 12, f: on ? C.ink : C.mid });
    let sz = 22; while (sz > 12 && tw(c[1], 700, sz) > 52) sz--;
    text(x + 4, 66, c[1], { w: 700, s: sz, f: on ? C.ink : C.text });
  });
}
function footer(msg) {
  fill(0, 218, 240, 22, C.surf);
  text(120, 234, msg, { w: 700, s: 13, a: "center" });
}
const partLabel = (p, w) => {
  if (tw(p.name, 700, 11) <= w - 5) return p.name;
  const short = p.name.split(" ").slice(1).join(" ");
  return tw(short, 700, 11) <= w - 5 ? short : "";
};

// the song as a timeline: sections are columns as wide as their bars (x repeats), tracks are rows
function drawTimeline(song, o = {}) {
  const L = [];
  let bar = 0;
  for (const s of song) { const len = M.secBars(P, s); L.push({ sec: s, start: bar, len, span: len * s.rep }); bar += len * s.rep; }
  const total = Math.max(bar, 1), plusW = o.ghost ? 0 : 12, x0 = 22, x1 = 238 - plusW;
  let w0 = 0, wn = total;
  if (total > 80) {                                           // a long song: a window of 64 bars round the cursor
    wn = 64;
    const c = L[Math.min(st.cur, L.length - 1)];
    if (c) w0 = clamp(c.start - 8, 0, total - wn);
  }
  const bw = (x1 - x0) / wn, X = (b) => x0 + (b - w0) * bw, top = 80;
  const r = o.ghost ? null : selRange();
  const np = st.playing ? nowPos() : null;
  for (let t = 0; t < 6; t++) {
    const y = top + 20 + t * 19;
    text(4, y + 14, t + 1, { w: 700, s: 15, f: st.mutes[t] ? C.dim : T[t].color });
    fill(x0, y, x1 - x0, 17, "#111");
  }
  L.forEach((e, i) => {
    const x = X(e.start), w = e.span * bw - 1.5;
    if (x + w < x0 || x > x1) return;
    const playing = np && np.secId === e.sec.id, inSel = r && i >= r[0] && i <= r[1] && (st.selA != null);
    if (o.ghost) stroke(x, top, w, 14, C.mid, 1, [2, 2]);
    else fill(x, top, w, 14, playing ? C.text : C.surf);
    const tc = playing ? C.ink : C.text;
    const nm = tw(e.sec.name, 700, 12) < w - 4 ? e.sec.name : (w > 8 ? e.sec.name[0] : "");
    text(x + 2, top + 12, nm, { w: 700, s: 12, f: tc });
    if (e.sec.rep > 1 && w > 28) text(x + w - 2, top + 12, "×" + e.sec.rep, { w: 700, s: 11, f: playing ? C.ink : C.mid, a: "right" });
    if (inSel) fill(x, top + 15, w, 2, C.text);
    for (let t = 0; t < 6; t++) {
      const y = top + 20 + t * 19, cell = e.sec.cells[t], part = cell && P.parts[cell.part];
      const pend = !o.ghost && st.pick?.pending && st.pick.secId === e.sec.id && st.pick.track === t;
      if (pend) { stroke(x, y, w, 17, T[t].color, 1.2, [3, 2]); text(x + 3, y + 13, pendingName(), { w: 700, s: 11, f: T[t].color }); continue; }
      if (!part) continue;
      if (o.ghost) stroke(x, y, w, 17, T[t].color, 1.2, [3, 2]);
      else { fill(x, y, w, 17, mixc(T[t].color, st.mutes[t] ? 0.2 : 0.45)); fill(x, y, w, 3, T[t].color); }
      // a shorter part loops: a notch at each of its loops; repeats: a darker line
      if (part.bars < e.len) for (let b = part.bars; b < e.len; b += part.bars) for (let rr = 0; rr < e.sec.rep; rr++) fill(X(e.start + rr * e.len + b) - 1, y + 4, 1, 13, T[t].color);
      for (let rr = 1; rr < e.sec.rep; rr++) fill(X(e.start + rr * e.len) - 1, y, 1.5, 17, C.bg);
      if (cell.end && P.parts[cell.end]) for (let rr = 0; rr < e.sec.rep; rr++) {
        const ex = X(e.start + rr * e.len + e.len - cell.endBars);
        const ew = cell.endBars * bw - (rr === e.sec.rep - 1 ? 1.5 : 0);
        if (o.ghost) fill(ex, y + 3, 1, 14, T[t].color); else fill(ex, y + 3, ew, 14, mixc(T[t].color, 0.8));
      }
      const lab = partLabel(part, Math.min(w, e.len * bw));
      if (lab) text(x + 3, y + 14, lab, { w: 700, s: 11, f: o.ghost ? T[t].color : C.text });
      if (part.ghost.length && !o.ghost) { fill(x + w - 7, y + 5, 5, 5, C.bg); stroke(x + w - 7, y + 5, 5, 5, C.text); }
    }
    if (!o.ghost && i === st.cur) stroke(x, top + 20 + st.track * 19, w, 17, C.text, 2);
  });
  if (!o.ghost) {
    const px = Math.min(X(total) + 2, 238 - 10);
    if (onPlus()) stroke(px, top, 10, 134, C.text, 2);
    text(px + 5, top + 12, "+", { w: 700, s: 14, f: onPlus() ? C.text : C.mid, a: "center" });
  }
  if (np) {
    const e = L.find((q) => q.sec.id === np.secId);
    if (e) { const b = e.start + (np.rep % e.sec.rep) * e.len + (np.step + np.frac) / 16; if (b >= w0 && b <= w0 + wn) fill(X(b), top, 1.5, 134, C.text); }
  }
}

// one section's notes, lane per track
function drawSection(sec) {
  const bars = M.secBars(P, sec), len = bars * 16, x0 = 22, x1 = 238, sw = (x1 - x0) / len, top = 78;
  const every = bars <= 8 ? 1 : 4;
  for (let b = 0; b < bars; b += every) { fill(x0 + b * 16 * sw, top, 1, 10, C.dim); text(x0 + b * 16 * sw + 2, top + 9, b + 1, { s: 10, f: C.mid }); }
  const np = st.playing ? nowPos() : null;
  for (let t = 0; t < 6; t++) {
    const y = top + 14 + t * 20, cell = sec.cells[t];
    text(4, y + 15, t + 1, { w: 700, s: 15, f: st.mutes[t] ? C.dim : T[t].color });
    fill(x0, y, x1 - x0, 18, C.lane);
    if (!cell) continue;
    if (cell.end && P.parts[cell.end]) fill(x0 + (len - cell.endBars * 16) * sw, y, cell.endBars * 16 * sw, 18, "#232323");
    const notes = [], ghosts = [];
    for (let s = 0; s < len; s++) {
      const ca = M.cellAt(P, sec, cell, s);
      if (!ca) continue;
      for (const n of ca.part.notes) if (n.s === ca.step) notes.push({ s, n });
      for (const n of ca.part.ghost) if (n.s === ca.step) ghosts.push({ s, n });
    }
    const all = notes.concat(ghosts);
    if (!all.length) continue;
    const drum = T[t].drum;
    const lo = drum ? 0 : Math.min(...all.map((q) => q.n.p)), hi = drum ? 7 : Math.max(...all.map((q) => q.n.p));
    const ny = (p) => {
      const v = drum ? M.DRUMS.indexOf(p) : p;
      return y + 15 - (hi === lo ? 7 : (v - lo) / (hi - lo) * 13);
    };
    for (const { s, n } of notes) fill(x0 + s * sw, ny(n.p), Math.max(1, n.l * sw - 0.5), 2, T[t].color);
    for (const { s, n } of ghosts) stroke(x0 + s * sw - 0.5, ny(n.p) - 1, Math.max(2, n.l * sw), 4, C.text, 0.8);
    if (ghosts.length) { fill(x1 - 34, y + 1, 33, 9, C.text); text(x1 - 17.5, y + 9, "TRYING", { w: 700, s: 9, f: C.ink, a: "center" }); }
  }
  stroke(x0 - 1, top + 14 + st.track * 20 - 1, x1 - x0 + 2, 20, C.text, 1);
  if (np && np.secId === sec.id) fill(x0 + (np.step + np.frac) * sw, top, 1.5, 136, C.text);
}

function drawPart(p) {
  const len = p.bars * 16, x0 = 6, x1 = 234, sw = (x1 - x0) / len, top = 80, h = 132, col = T[p.track].color;
  fill(x0, top + 12, x1 - x0, h - 12, C.lane);
  for (let b = 0; b < p.bars; b++) { fill(x0 + b * 16 * sw, top + 12, 1, h - 12, b % 4 ? "#222" : "#333"); if (p.bars <= 8 || b % 4 === 0) text(x0 + b * 16 * sw + 2, top + 9, b + 1, { s: 10, f: C.mid }); }
  const all = p.notes.concat(p.ghost).filter((n) => n.s < len);
  if (!all.length) { text(120, top + 60, "PRESS REC, THEN PLAY", { w: 700, s: 15, a: "center" }); text(120, top + 80, "AND PLAY THE KEYS", { s: 13, f: C.mid, a: "center" }); return; }
  const drum = T[p.track].drum, val = (n) => drum ? M.DRUMS.indexOf(n.p) : n.p;
  const lo = Math.min(...all.map(val)) - 1, hi = Math.max(...all.map(val)) + 1;
  const ny = (n) => top + h - 6 - (val(n) - lo) / (hi - lo) * (h - 22);
  for (const n of p.notes) if (n.s < len) fill(x0 + n.s * sw, ny(n) - 2, Math.max(1.5, n.l * sw - 0.5), 4, col);
  for (const n of p.ghost) if (n.s < len) stroke(x0 + n.s * sw, ny(n) - 2.5, Math.max(2, n.l * sw), 5, C.text, 0.8);
  // the playhead, when this part sounds
  const np = st.playing ? nowPos() : null;
  if (np) {
    const sec = secById(np.secId), ca = sec && M.cellAt(P, sec, sec.cells[p.track], np.step);
    if (ca && ca.part.id === p.id) fill(x0 + (ca.step + np.frac) * sw, top + 12, 1.5, h - 12, C.text);
  }
}

function drawPerform() {
  const top = 80;
  text(4, top + 10, "SECTIONS ON THE WHITE KEYS", { s: 11, f: C.mid });
  const np = st.playing ? nowPos() : null;
  P.song.slice(0, 16).forEach((s, i) => {
    const x = 4 + (i % 8) * 29, y = top + 16 + Math.floor(i / 8) * 28;
    const playing = np ? np.secId === s.id : st.perfSec === s.id, queued = st.queued === s.id;
    if (playing) fill(x, y, 26, 24, C.text);
    else if (queued) stroke(x, y, 26, 24, C.text, 2);
    else fill(x, y, 26, 24, C.surf);
    let nm = s.name; while (nm.length > 1 && tw(nm, 700, 13) > 23) nm = nm.slice(0, -1);
    text(x + 13, y + 17, nm, { w: 700, s: 13, f: playing ? C.ink : C.text, a: "center" });
  });
  const my = top + 76;
  text(4, my, "MUTES ON THE BLACK KEYS", { s: 11, f: C.mid });
  for (let t = 0; t < 6; t++) {
    const x = 4 + t * 39, y = my + 6, m = st.mutes[t], next = st.mutesNext[t] !== m;
    fill(x, y, 35, 22, m ? C.surf : T[t].color);
    if (next) stroke(x, y, 35, 22, C.text, 2);
    text(x + 17.5, y + 16, t + 1, { w: 700, s: 15, f: m ? T[t].color : C.ink, a: "center" });
    if (m) text(x + 33, y + 9, "M", { w: 700, s: 9, f: C.rec, a: "right" });
  }
  const ly = my + 44;
  if (st.capture) {
    g.fillStyle = C.rec; g.beginPath(); g.arc(9, ly - 4, 4, 0, 7); g.fill();
    text(17, ly, `CAPTURING · ${st.capLog.length} PASS${st.capLog.length === 1 ? "" : "ES"}`, { w: 700, s: 12 });
  } else text(4, ly, "REC: CAPTURE WHAT YOU PLAY", { s: 12, f: C.mid });
  const q = st.queued && secById(st.queued);
  text(4, ly + 18, q ? `NEXT: ${q.name} AT THE END OF THIS SECTION` : st.playing ? "THE SECTION LOOPS UNTIL YOU PICK ANOTHER" : "PLAY STARTS THE LIT SECTION", { s: 12, f: C.mid });
}

function drawShiftMap() {
  fill(0, 76, 240, 164, C.bg);
  const items = st.view === "part"
    ? [["PLAY", "JUMP HERE"], ["SAVE", "KEEP TAKE"], ["REC", "DROP TAKE"], ["ARP", "LOCK PERFORM"]]
    : [["PRESETS", "SELECT MORE"], ["OCT−", "COPY"], ["OCT+", "PASTE"], ["EDIT", "DELETE"], ["PLAY", "JUMP HERE"], ["SAVE", "KEEP TAKE"], ["REC", "DROP TAKE"], ["ARP", "LOCK PERFORM"]];
  items.forEach(([k, v], i) => {
    const x = (i % 2) * 120, y = 80 + Math.floor(i / 2) * 34;
    fill(x + 2, y, 116, 31, C.surf);
    text(x + 7, y + 12, "+ " + k, { s: 11, f: C.mid });
    text(x + 7, y + 27, v, { w: 700, s: 15 });
  });
  text(120, 234, "HOME HELD = SHIFT", { s: 12, f: C.mid, a: "center" });
}

function drawPicker() {
  const p = st.pick;
  if (!p || (!p.pending && performance.now() > p.until)) return;
  const n = p.items.length, show = Math.min(n, 6), first = clamp(p.idx - 2, 0, Math.max(0, n - show));
  const h = 6 + show * 20;
  fill(0, 74, 124, h, C.surf); fill(0, 74, 3, h, T[p.track].color);
  for (let i = 0; i < show; i++) {
    const it = p.items[first + i], y = 78 + i * 20, sel = first + i === p.idx;
    let label = it === null ? "—" : it === "NEW" ? "NEW" : it === "COPY" ? "COPY" : P.parts[it]?.name;
    if (it === "COPY" || it === "NEW") label += sel ? " → " + pendingName() : "";
    if (sel) fill(5, y, 116, 18, C.text);
    text(10, y + 14, label, { w: 700, s: 14, f: sel ? C.ink : (typeof it === "string" && !it.startsWith("p") ? C.mid : C.text) });
  }
}

function render() {
  fill(0, 0, 240, 240, C.bg);
  const homeAlone = held.has(B.HOME) && !held.get(B.HOME).used && performance.now() - held.get(B.HOME).t > 350;
  let foot = null;
  if (st.view === "captured") {
    header("CAPTURED");
    const bars = st.captured.reduce((a, r) => { const s = secById(r.secId); return a + (s ? M.secBars(P, s) * r.rep : 0); }, 0);
    cards([["SECTIONS", String(st.captured.length)], ["BARS", String(bars)], null, null]);
    const ghost = st.captured.map((r) => { const s = secById(r.secId); return s && { ...s, rep: r.rep, name: r.mutes.some(Boolean) ? s.name + "'" : s.name, cells: s.cells.map((c, i) => (r.mutes[i] ? null : c)) }; }).filter(Boolean);
    drawTimeline(ghost, { ghost: true });
    foot = "OCT+ KEEP   ·   OCT− DISCARD";
  } else if (perfShown()) {
    header("PERFORM");
    const np = st.playing ? nowPos() : null, nowS = secById(np ? np.secId : st.perfSec), nextS = st.queued && secById(st.queued);
    const muted = st.mutesNext.map((m, i) => (m ? i + 1 : "")).join("");
    cards([["NOW", nowS ? nowS.name : "—"], ["NEXT", nextS ? nextS.name : "—"], ["MUTED", muted || "—"], ["CAPTURE", st.capture ? "ON" : "OFF", st.capture]]);
    drawPerform();
  } else if (st.view === "part") {
    const p = P.parts[st.partId];
    if (!p) { st.view = "song"; return render(); }
    header(p.name);
    cards([["LENGTH", `${p.bars} BARS`], null, null, null]);
    drawPart(p);
  } else if (st.view === "section" && !onPlus()) {
    const sec = curSec(), cell = sec.cells[st.track];
    header(`SECTION ${sec.name}`);
    const part = cell && P.parts[cell.part];
    cards([["PART", part ? part.name : "—"], ["ENDING", cell?.end ? P.parts[cell.end]?.name || "—" : "—"],
           ["END BARS", cell?.end ? String(cell.endBars) : "--"], ["LOOP", st.loop ? "ON" : "OFF", st.loop]]);
    drawSection(sec);
  } else {
    header("SONG");
    const sec = onPlus() ? null : curSec(), cell = sec?.cells[st.track], part = cell && P.parts[cell.part];
    cards(sec ? [["PART", part ? part.name : "—"], ["BARS", sec.bars ? String(sec.bars) : `AUTO ${M.autoBars(P, sec)}`],
                 ["REPEAT", "×" + sec.rep], ["LOOP", st.loop ? "ON" : "OFF", st.loop]]
              : [["PART", "+ NEW"], null, null, null]);
    drawTimeline(P.song);
    if (P.song.length === 1 && P.song[0].cells.every((c) => !c)) {
      fill(30, 126, 200, 50, C.bg); stroke(30, 126, 200, 50, C.line);
      text(130, 147, "TURN K1 FOR A NEW PART", { w: 700, s: 15, a: "center" });
      text(130, 166, "OR PRESS REC AND PLAY", { s: 13, f: C.mid, a: "center" });
    }
    drawPicker();
  }
  if (!foot && !perfShown() && Object.values(P.parts).some((p) => p.ghost.length)) foot = "TRYING · HOME+SAVE KEEP · HOME+REC DROP";
  if (st.pick?.pending && st.view !== "captured") foot = `OCT+ ${st.pick.pending === "NEW" ? "NEW" : "COPY"}: ${pendingName()}  ·  OCT− CANCEL`;
  if (homeAlone) drawShiftMap();
  if (st.toast && performance.now() < st.toast.until) foot = st.toast.text;
  if (foot && !homeAlone) footer(foot);
}

// ------------------------------------------------------------------ the panel: drawing, LEDs, pointer and keyboard
const svg = document.getElementById("panel"), device = document.getElementById("device");
const knobs = [], buttons = [], keys = [];
const angle = Object.fromEntries(KNOBS.map((n) => [n, 0]));
const latched = new Set();
function build() {
  for (const d of device.querySelectorAll(".hit")) d.remove();
  const Pn = window.PANEL.draw(svg, "wide"), L = Pn.L;
  const [sx, sy, ss] = Pn.screen;
  Object.assign(cv.style, { left: `${sx / L.w * 100}%`, top: `${sy / L.h * 100}%`, width: `${ss / L.w * 100}%`, height: `${ss / L.h * 100}%` });
  knobs.push(...Pn.knobs); buttons.push(...Pn.buttons); Pn.keys.forEach((k, i) => { keys[i] = k; });
  const hit = (c, cls) => {
    const b = c.g.getBBox(), d = document.createElement("div");
    d.className = "hit" + (cls ? " " + cls : "");
    Object.assign(d.style, { left: `${b.x / L.w * 100}%`, top: `${b.y / L.h * 100}%`, width: `${b.width / L.w * 100}%`, height: `${b.height / L.h * 100}%` });
    d.title = c.name;
    d.addEventListener("contextmenu", (e) => e.preventDefault());
    device.appendChild(d);
    c.hit = d;
  };
  knobs.forEach((k) => { hit(k, "knob"); bindKnob(k); });
  buttons.forEach((b) => { hit(b); bindButton(b); });
  keys.forEach((k, i) => { hit(k); bindKey(k, i); });
}
function bindButton(b) {
  b.hit.addEventListener("pointerdown", (e) => {
    e.preventDefault();
    if (latched.has(b.bit)) { latched.delete(b.bit); up(b.bit); return; }
    if (e.shiftKey || e.button === 2) { latched.add(b.bit); down(b.bit); return; }
    b.hit.setPointerCapture(e.pointerId);
    down(b.bit);
    const end = () => { b.hit.removeEventListener("pointerup", end); b.hit.removeEventListener("pointercancel", end); up(b.bit); };
    b.hit.addEventListener("pointerup", end);
    b.hit.addEventListener("pointercancel", end);
  });
}
function bindKey(k, i) {
  k.hit.addEventListener("pointerdown", (e) => {
    e.preventDefault();
    k.hit.setPointerCapture(e.pointerId);
    st.count++;
    keyDown(i);
    const end = () => { k.hit.removeEventListener("pointerup", end); k.hit.removeEventListener("pointercancel", end); keyUp(i); };
    k.hit.addEventListener("pointerup", end);
    k.hit.addEventListener("pointercancel", end);
  });
}
function turnKnob(k, n) {
  if (!n || k.role === "master") return;
  angle[k.name] = (angle[k.name] + n * 18) % 360;
  for (let i = 0; i < Math.abs(n); i++) turn(k.role, Math.sign(n));
}
function bindKnob(k) {
  let drag = null, wheel = 0;
  k.hit.addEventListener("pointerdown", (e) => { e.preventDefault(); k.hit.setPointerCapture(e.pointerId); drag = { y: e.clientY, acc: 0 }; });
  k.hit.addEventListener("pointermove", (e) => {
    if (!drag) return;
    drag.acc += drag.y - e.clientY; drag.y = e.clientY;
    const n = Math.trunc(drag.acc / 10);
    if (n) { drag.acc -= n * 10; turnKnob(k, n); }
  });
  k.hit.addEventListener("pointerup", () => { drag = null; });
  k.hit.addEventListener("wheel", (e) => {
    e.preventDefault();
    const dy = e.deltaMode === 1 ? e.deltaY * 33 : e.deltaY;
    if (Math.abs(dy) >= 50) { turnKnob(k, dy < 0 ? 1 : -1); wheel = 0; return; }
    wheel -= dy;
    const n = Math.trunc(wheel / 25);
    if (n) { wheel -= n * 25; turnKnob(k, n); }
  }, { passive: false });
}
// the computer keyboard: the emulator's map (keys on Z/A and Q rows, buttons on the number row, [ ] OCT,
// up/down SELECT, left/right ALGORITHM) plus shift + left/right for PRESETS, and space for PLAY
const KEYMAP = {};
["KeyZ", "KeyX", "KeyC", "KeyV", "KeyB", "KeyN", "KeyM", "Comma", "Period", "Slash"].forEach((c, i) => KEYMAP[c] = { key: WHITE[i] });
[["KeyS", 1], ["KeyD", 3], ["KeyF", 5], ["KeyH", 8], ["KeyJ", 10], ["KeyL", 13], ["Semicolon", 15], ["Quote", 17]].forEach(([c, k]) => KEYMAP[c] = { key: k });
["KeyQ", "KeyW", "KeyE", "KeyR", "KeyT", "KeyY", "KeyU", "KeyI", "KeyO"].forEach((c, i) => KEYMAP[c] = { key: 18 + i });
["Digit1", "Digit2", "Digit3", "Digit4", "Digit5", "Digit6", "Digit7", "Digit8", "Digit9", "Digit0", "Minus", "Equal"].forEach((c, i) => KEYMAP[c] = { btn: B[[...ROW1, ...ROW2][i]] });
Object.assign(KEYMAP, { BracketLeft: { btn: B["OCT-"] }, BracketRight: { btn: B["OCT+"] }, Space: { btn: B.PLAY } });
addEventListener("keydown", (e) => {
  if (e.metaKey || e.ctrlKey || e.altKey) return;
  const enc = { ArrowUp: [EN.SELECT, 1], ArrowDown: [EN.SELECT, -1], ArrowRight: [EN.ALGORITHM, 1], ArrowLeft: [EN.ALGORITHM, -1] }[e.code];
  if (enc) {
    e.preventDefault();
    let [role, n] = enc;
    if (e.shiftKey && role === EN.ALGORITHM) role = EN.PRESETS;
    turnKnob(knobs.find((k) => k.role === role), n);
    return;
  }
  const m = KEYMAP[e.code];
  if (!m) return;
  e.preventDefault();
  if (e.repeat) return;
  if (m.key !== undefined) { st.count++; keyDown(m.key); } else down(m.btn);
});
addEventListener("keyup", (e) => {
  const m = KEYMAP[e.code];
  if (!m) return;
  if (m.key !== undefined) keyUp(m.key); else up(m.btn);
});

function lights() {
  const np = st.playing ? nowPos() : null;
  for (const b of buttons) {
    let lit = false;
    if (b.bit === B.HOME) lit = st.view === "song" || st.view === "section";
    if (b.bit === B.SEQ) lit = st.view === "part";
    if (b.bit === B.ARP) lit = perfShown();
    if (b.bit === B.REC) lit = st.rec || st.capture;
    b.g.classList.toggle("lit", lit && b.bit !== B.PLAY);
    b.g.classList.toggle("green", b.bit === B.PLAY && st.playing);
    b.g.classList.toggle("held", held.has(b.bit));
    b.g.classList.toggle("latched", latched.has(b.bit));
  }
  keys.forEach((k, i) => {
    let lit = keysDown.has(i), br = false;
    if (perfShown()) {
      const wi = WHITE.indexOf(i), bi = BLACK.indexOf(i);
      if (wi >= 0 && P.song[wi]) { lit = np ? np.secId === P.song[wi].id : st.perfSec === P.song[wi].id; br = !lit; }
      if (bi >= 0 && bi < 6) lit = !st.mutes[bi];
    }
    k.g.classList.toggle("lit", lit);
    k.g.classList.toggle("breath", br);
  });
  for (const k of knobs) if (k.ind) k.ind.setAttribute("transform", `rotate(${angle[k.name]} ${k.x} ${k.y})`);
}

// ------------------------------------------------------------------ the page around the unit
document.getElementById("example").onclick = () => { setProject(M.exampleProject()); toast("EXAMPLE SONG"); };
document.getElementById("empty").onclick = () => { setProject(M.emptyProject()); toast("NEW PROJECT"); };
document.getElementById("reset").onclick = () => { st.count = 0; };
const countEl = document.getElementById("count");

// for testing: drive the controls from the console, and #screen shows the screen alone, large
window.__proto = { st, get P() { return P; }, down, up, turn, keyDown, keyUp, B, EN };
const big = () => location.hash === "#screen" &&
  Object.assign(cv.style, { position: "fixed", left: "0", top: "0", width: "100vmin", height: "100vmin", zIndex: 9 });

function frame() {
  big();
  render();
  lights();
  countEl.textContent = st.count;
  requestAnimationFrame(frame);
}
Promise.all([
  new FontFace("BC", "url(../../../web/fonts/BarlowCondensed-Bold.ttf)", { weight: "700" }).load(),
  new FontFace("BC", "url(../../../web/fonts/BarlowCondensed-Medium.ttf)", { weight: "500" }).load(),
]).then((fs) => fs.forEach((f) => document.fonts.add(f)), () => {}).finally(() => { build(); frame(); });
