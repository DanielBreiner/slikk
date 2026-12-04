// The song model the composing prototype runs (research/04-composing/03-interactions.md, model C):
// a song is a list of sections; a section has a length in bars (AUTO: its longest part), repeats and a cell per
// track; a cell plays one of its track's parts, looped, with an optional ending part for its last bars.
// Steps are 1/16; a bar is 16 steps.

export const STEPS_PER_BAR = 16;

export const TRACKS = [
  { name: "BASS", short: "BASS", wave: "square", oct: -1, color: "#ff5a36" },
  { name: "MELODY", short: "MEL", wave: "triangle", oct: 1, color: "#22c3b4" },
  { name: "DRUMS", short: "DRUMS", drum: true, oct: 0, color: "#ffbf00" },
  { name: "HARMONY", short: "HARM", wave: "triangle", oct: 0, color: "#9580ff" },
  { name: "LEAD", short: "LEAD", wave: "pulse", oct: 1, color: "#ff6fae" },
  { name: "CHORD", short: "CHRD", wave: "pulse", oct: 0, color: "#a3e635" },
];

// drum sounds by note: what a key plays on the DRUMS track (white keys from F3), and how the lanes are drawn
export const DRUMS = [36, 38, 42, 46, 45, 47, 50, 49];                  // kick snare hat open-hat tom-lo tom-mid tom-hi crash
export const DRUM_NAMES = { 36: "KICK", 38: "SNARE", 42: "HAT", 46: "OPEN", 45: "TOM L", 47: "TOM M", 50: "TOM H", 49: "CRASH" };

export const clone = (o) => JSON.parse(JSON.stringify(o));

export function emptyProject() {
  const p = { bpm: 120, nextId: 1, parts: {}, song: [] };
  p.song.push(newSection(p, "A"));
  return p;
}

export function newSection(p, name) {
  return { id: p.nextId++, name: name || nextLetter(p), bars: 0, rep: 1, cells: [null, null, null, null, null, null] };
}

export function nextLetter(p) {
  const used = new Set(p.song.map((s) => s.name));
  for (const c of "ABCDEFGHIJKLMNOPQRSTUVWXYZ") if (!used.has(c)) return c;
  return "S" + p.song.length;
}

export function newPart(p, track, bars, name) {
  const id = "p" + p.nextId++;
  p.parts[id] = { id, track, bars, name: name || partName(p, track), notes: [], ghost: [] };
  return p.parts[id];
}

// BASS A, BASS B ... per track
export function partName(p, track) {
  const used = new Set(Object.values(p.parts).filter((x) => x.track === track).map((x) => x.name));
  for (const c of "ABCDEFGHIJKLMNOPQRSTUVWXYZ") {
    const n = `${TRACKS[track].short} ${c}`;
    if (!used.has(n)) return n;
  }
  return `${TRACKS[track].short} ${Object.keys(p.parts).length}`;
}

// MEL A -> MEL A2, MEL A2 -> MEL A3 (the first free)
export function copyName(p, name) {
  const used = new Set(Object.values(p.parts).map((x) => x.name));
  const base = name.replace(/\d+$/, "");
  for (let i = 2; i < 100; i++) if (!used.has(base + i)) return base + i;
  return name + "+";
}

export function copyPart(p, src) {
  const id = "p" + p.nextId++;
  p.parts[id] = { id, track: src.track, bars: src.bars, name: copyName(p, src.name), notes: clone(src.notes), ghost: [] };
  return p.parts[id];
}

export const partsOf = (p, track) => Object.values(p.parts).filter((x) => x.track === track);

export function autoBars(p, sec) {
  let m = 0;
  for (const c of sec.cells) if (c && p.parts[c.part]) m = Math.max(m, p.parts[c.part].bars);
  return m || 4;
}
export const secBars = (p, sec) => sec.bars || autoBars(p, sec);
export const secSteps = (p, sec) => secBars(p, sec) * STEPS_PER_BAR;

// where each section starts on the timeline, in bars, with its repeats
export function layout(p) {
  let bar = 0;
  return p.song.map((s) => {
    const len = secBars(p, s), o = { sec: s, start: bar, len, span: len * s.rep };
    bar += o.span;
    return o;
  });
}

// the part a cell plays at a step of its section (the ending in its last bars), and the step within that part
export function cellAt(p, sec, cell, step) {
  if (!cell) return null;
  const len = secSteps(p, sec);
  if (cell.end && p.parts[cell.end]) {
    const endFrom = len - cell.endBars * STEPS_PER_BAR;
    if (step >= endFrom) {
      const e = p.parts[cell.end];
      return { part: e, step: (step - endFrom) % (e.bars * STEPS_PER_BAR) };
    }
  }
  const part = p.parts[cell.part];
  if (!part) return null;
  return { part, step: step % (part.bars * STEPS_PER_BAR) };
}

// ------------------------------------------------------------------ the example song
// The owner's reference (research/04-composing/01-frame.md): bass, melody, drums, harmony; sections A and B of 16
// bars; the drums a 4-bar loop. Around it, as in the mockups: an INTRO and an OUTRO, A again with MEL A2, and a FILL
// at the end of B. The notes are generated: chiptune in A minor, one chord a bar.
function rng(seed) { return () => (seed = (seed * 1664525 + 1013904223) % 4294967296) / 4294967296; }

const CH = { Am: [57, 60, 64], F: [53, 57, 60], C: [55, 60, 64], G: [55, 59, 62], Em: [55, 59, 64], Dm: [57, 62, 65] };
const ROOT = { Am: 45, F: 41, C: 48, G: 43, Em: 40, Dm: 38 };
const SCALE = [57, 59, 60, 62, 64, 65, 67, 69, 71, 72, 74, 76];          // A minor from A3

function bass(prog) {
  const n = [];
  prog.forEach((c, b) => {
    const r = ROOT[c];
    [[0, 0, 2], [2, 0, 2], [4, 12, 2], [6, 0, 2], [8, 0, 2], [10, 12, 2], [12, 7, 2], [14, 12, 2]]
      .forEach(([s, i, l]) => n.push({ s: b * 16 + s, l, p: r + i, v: 100 }));
  });
  return n;
}
function harmony(prog) {
  const n = [];
  prog.forEach((c, b) => {
    const t = CH[c];
    for (let i = 0; i < 8; i++) n.push({ s: b * 16 + i * 2, l: 2, p: t[[0, 1, 2, 1][i % 4]], v: 70 });
  });
  return n;
}
function melody(prog, seed, lift) {
  const r = rng(seed), out = [];
  const rhythms = [[0, 4, 6, 8, 12], [0, 2, 4, 8, 10, 12], [0, 3, 6, 8, 11, 14], [0, 4, 8, 10, 12, 14]];
  const phrase = (bar0, chords, rs) => {
    let deg = 7;
    chords.forEach((c, b) => {
      const rh = rhythms[rs[b % rs.length]];
      rh.forEach((s, i) => {
        const tones = CH[c].map((x) => x + 12);
        let p;
        if (i === 0) p = tones[Math.floor(r() * 3)];
        else { deg = Math.max(2, Math.min(11, deg + [-2, -1, 1, 2, 1, -1][Math.floor(r() * 6)])); p = SCALE[deg] + 12; }
        const next = i + 1 < rh.length ? rh[i + 1] : 16;
        out.push({ s: (bar0 + b) * 16 + s, l: Math.max(1, next - s - (r() < 0.3 ? 1 : 0)), p, v: 100 });
      });
    });
  };
  const rs = [Math.floor(r() * 4), Math.floor(r() * 4), Math.floor(r() * 4), Math.floor(r() * 4)];
  for (let q = 0; q < prog.length / 4; q++) phrase(q * 4, prog.slice(q * 4, q * 4 + 4), q === 2 ? [rs[3], rs[2]] : rs);
  if (lift) for (const n of out) if (n.s >= 12 * 16) n.p += 12;
  // two voices, as the owner's melody: a third under each long note
  for (const n of [...out]) if (n.l >= 4) out.push({ s: n.s, l: n.l, p: n.p - 4, v: 80 });
  return out;
}
function drums(fill) {
  const n = [];
  for (let b = 0; b < (fill ? 1 : 4); b++) {
    if (fill) {
      for (let s = 0; s < 16; s++) n.push({ s, l: 1, p: s < 8 ? 38 : [50, 50, 47, 47, 45, 45, 45, 36][s - 8], v: 60 + s * 4 });
      n.push({ s: 0, l: 1, p: 36, v: 110 });
      continue;
    }
    for (const s of [0, 6, 10]) n.push({ s: b * 16 + s, l: 1, p: 36, v: 115 });
    for (const s of [4, 12]) n.push({ s: b * 16 + s, l: 1, p: 38, v: 105 });
    for (let s = 0; s < 16; s += 2) n.push({ s: b * 16 + s, l: 1, p: s === 14 && b === 3 ? 46 : 42, v: s % 4 ? 60 : 85 });
  }
  return n;
}

export function exampleProject() {
  const p = { bpm: 140, nextId: 1, parts: {}, song: [] };
  const progA = ["Am", "F", "C", "G", "Am", "F", "C", "G", "Dm", "F", "C", "G", "Am", "F", "G", "Am"];
  const progB = ["F", "G", "Em", "Am", "F", "G", "C", "C", "Dm", "Em", "F", "G", "F", "G", "Em", "Am"];
  const mk = (track, bars, name, notes) => { const x = newPart(p, track, bars, name); x.notes = notes; return x.id; };
  const bassA = mk(0, 16, "BASS A", bass(progA)), bassB = mk(0, 16, "BASS B", bass(progB));
  const melA = mk(1, 16, "MEL A", melody(progA, 11)), melB = mk(1, 16, "MEL B1", melody(progB, 29));
  const melA2 = mk(1, 16, "MEL A2", melody(progA, 11, true));
  const drm = mk(2, 4, "DRUMS", drums(false)), fill = mk(2, 1, "FILL", drums(true));
  const harmA = mk(3, 16, "HARM A", harmony(progA)), harmB = mk(3, 16, "HARM B", harmony(progB));
  const cell = (part, end, endBars = 1) => ({ part, end: end || null, endBars });
  const sec = (name, bars, cells) => { const s = newSection(p, name); s.bars = bars; s.cells = cells.concat([null, null, null, null, null, null]).slice(0, 6); return s; };
  p.song = [
    sec("INTRO", 4, [null, null, cell(drm, fill), cell(harmA)]),
    sec("A", 0, [cell(bassA), cell(melA), cell(drm), cell(harmA)]),
    sec("B", 0, [cell(bassB), cell(melB), cell(drm, fill), cell(harmB)]),
    sec("A", 0, [cell(bassA), cell(melA2), cell(drm), cell(harmA)]),
    sec("OUTRO", 4, [cell(bassA), null, null, null]),
  ];
  return p;
}
