// Simple chiptune voices for the prototype (Web Audio). Not Skiff's engines: just enough to hear a song.
import { TRACKS } from "./model.js";

let ac = null, out = null, noise = null, pulse = null;

export function start() {
  if (ac) return ac.resume();
  ac = new AudioContext();
  out = ac.createGain();
  out.gain.value = 0.55;
  const comp = ac.createDynamicsCompressor();
  out.connect(comp).connect(ac.destination);
  noise = ac.createBuffer(1, ac.sampleRate, ac.sampleRate);
  const d = noise.getChannelData(0);
  for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1;
  // a 25 % pulse
  const n = 32, re = new Float32Array(n), im = new Float32Array(n);
  for (let k = 1; k < n; k++) re[k] = (2 / (k * Math.PI)) * Math.sin(k * Math.PI * 0.25);
  pulse = ac.createPeriodicWave(re, im);
  return ac.resume();
}
export const now = () => (ac ? ac.currentTime : 0);
export const ready = () => !!ac;

const hz = (m) => 440 * 2 ** ((m - 69) / 12);
const LEVEL = { square: 0.09, triangle: 0.26, pulse: 0.08 };

// a pitched voice; returns a handle with stop(time)
function tone(track, midi, t, vel, dest = out) {
  const tr = TRACKS[track], o = ac.createOscillator(), g = ac.createGain();
  if (tr.wave === "pulse") o.setPeriodicWave(pulse); else o.type = tr.wave;
  o.frequency.value = hz(midi);
  const lv = LEVEL[tr.wave] * (vel / 110);
  g.gain.setValueAtTime(0, t);
  g.gain.linearRampToValueAtTime(lv, t + 0.004);
  g.gain.setTargetAtTime(lv * 0.7, t + 0.01, 0.15);
  o.connect(g).connect(dest);
  o.start(t);
  return {
    stop(te) {
      te = Math.max(te, t + 0.02);
      g.gain.cancelScheduledValues(te);
      g.gain.setTargetAtTime(0, te, 0.015);
      o.stop(te + 0.12);
    },
  };
}

function noiseHit(t, freq, type, decay, lv) {
  const s = ac.createBufferSource(), f = ac.createBiquadFilter(), g = ac.createGain();
  s.buffer = noise;
  f.type = type; f.frequency.value = freq;
  g.gain.setValueAtTime(lv, t);
  g.gain.exponentialRampToValueAtTime(0.001, t + decay);
  s.connect(f).connect(g).connect(out);
  s.start(t, Math.random() * 0.5);
  s.stop(t + decay + 0.02);
}
function sweep(t, f0, f1, decay, lv, type = "sine") {
  const o = ac.createOscillator(), g = ac.createGain();
  o.type = type;
  o.frequency.setValueAtTime(f0, t);
  o.frequency.exponentialRampToValueAtTime(f1, t + decay * 0.6);
  g.gain.setValueAtTime(lv, t);
  g.gain.exponentialRampToValueAtTime(0.001, t + decay);
  o.connect(g).connect(out);
  o.start(t);
  o.stop(t + decay + 0.02);
}
function drum(p, t, vel) {
  const v = vel / 110;
  switch (p) {
    case 36: sweep(t, 160, 42, 0.28, 0.9 * v); break;
    case 38: noiseHit(t, 1200, "highpass", 0.16, 0.35 * v); sweep(t, 220, 160, 0.08, 0.3 * v, "triangle"); break;
    case 42: noiseHit(t, 7000, "highpass", 0.045, 0.16 * v); break;
    case 46: noiseHit(t, 6000, "highpass", 0.25, 0.14 * v); break;
    case 45: sweep(t, 140, 90, 0.25, 0.6 * v); break;
    case 47: sweep(t, 190, 120, 0.22, 0.6 * v); break;
    case 50: sweep(t, 260, 170, 0.2, 0.6 * v); break;
    case 49: noiseHit(t, 4000, "highpass", 0.9, 0.16 * v); break;
  }
}

// a scheduled note of a part
export function note(track, midi, t, dur, vel) {
  if (!ac) return;
  if (TRACKS[track].drum) { drum(midi, t, vel); return; }
  tone(track, midi, t, vel).stop(t + dur);
}

// a key held: sounds now, until release
export function keyOn(track, midi, vel = 100) {
  if (!ac) return null;
  const t = ac.currentTime;
  if (TRACKS[track].drum) { drum(midi, t, vel); return null; }
  return tone(track, midi, t, vel);
}

// the count-in / UI click
export function click(t, hi) {
  if (!ac) return;
  sweep(t, hi ? 2000 : 1400, hi ? 1900 : 1300, 0.03, 0.15, "square");
}
