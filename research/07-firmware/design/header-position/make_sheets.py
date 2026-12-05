#!/usr/bin/env python3
"""Every picture of this doc, from build/screens/ppm (python3 tools/screens/library.py: today) and build/design
(render.py with prototype.patch applied: the looks). Writes the PNGs next to this file.

    python3 research/07-firmware/design/header-position/make_sheets.py
"""
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..'))
LIB = os.path.join(ROOT, 'build', 'screens', 'ppm')
DES = os.path.join(ROOT, 'build', 'design')


def sheet(out, items, scale=2, crop='0:24', cols=2):
    a = [sys.executable, os.path.join(HERE, 'sheet.py'), os.path.join(HERE, out), '--scale', str(scale), '--cols', str(cols)]
    if crop:
        a += ['--crop', crop]
    subprocess.check_call(a + ['%s:%s:%s' % it for it in items], stdout=subprocess.DEVNULL)
    print(out)


def lib(i, lab): return (LIB, i, lab)
def v(n, st, lab): return (os.path.join(DES, 'v%d' % n, 'ppm'), st, lab)


# ---- today (the screen library's renders; BPM LOCK off there, so the knob shows after BPM)
sheet('now-headers.png', [
    lib('home_analog', '1 PLAYING (HOME)'), lib('scene_home_idle', '2 STOPPED'),
    lib('scene_countin', '3 COUNT-IN 1 BAR'), lib('scene_countin_2bars', '4 COUNT-IN 2 BARS (NOTES)'),
    lib('scene_head_play_rec', '5 REC: SELECTED TRACK ARMED'), lib('scene_head_rec_other', '6 REC: ANOTHER TRACK ARMED'),
    lib('scene_head_downbeat', '7 "DOWNBEAT" (16.2.13)'), lib('scene_head_beat_2', '8 "BEAT 2" (16.2.14) = 7'),
    lib('scene_head_bpm_turn', '9 BPM TURNED'), lib('scene_head_bpm_lock', '10 BPM LOCK ON: NO KNOB'),
    lib('scene_state_clock', '11 EXT CLOCK: WAIT USB'), lib('scene_song_playing', '12 SONG PAGE: BAR 1 OF 8'),
    lib('scene_song_strip', '13 HOME + SONG: THE STRIP'), lib('scene_song_tl_play', '14 SONG TIMELINE PLAYING'),
    lib('scene_mock_seq', '15 NOTES 7 (CURSOR STEP)'), lib('scene_home', '16 OCT +2'),
    lib('scene_message', '17 A MESSAGE HIDES IT'), lib('scene_head_project', '18 STOPPED, A PAGE')], scale=2)
sheet('now-screens.png', [lib('home_analog', 'HOME PLAYING'), lib('scene_countin', 'COUNT-IN'),
                          lib('scene_song_playing', 'SONG PAGE'), lib('scene_song_tl_play', 'SONG TIMELINE')],
      scale=1, crop=None, cols=4)
sheet('now-problems.png', [
    v(0, 'f0', 'CLOCK 1.1  SHOWS 1.1'), v(0, 'f4', 'CLOCK 1.2  SHOWS 1.2'),
    v(0, 'div_8', '1/8 TRACK: CLOCK 2.2  SHOWS 1.3'), v(0, 'trip_16t', '16T TRACK: CLOCK 3.2  SHOWS 1.2'),
    v(0, 'odd_12', '12 STEPS: CLOCK 3.1  SHOWS 1.3'), v(0, 'chain', 'CHAIN STEP 71/128: SHOWS 1.2'),
    v(0, 'long_64', '64 STEPS: 3.2 OF HOW MANY'), v(0, 'worst', 'LONG NAME + KNOB: BOX ON KNOB')], scale=2)

# ---- each look: the beat as frames (each beat's first 16th, then its second), then the states
FR = [('stop', 'STOPPED'), ('f0', 'BEAT 1 FIRST 16TH (FLASH)'), ('f1', 'BEAT 1 LATER'), ('f4', 'BEAT 2 FIRST 16TH'),
      ('f5', 'BEAT 2 LATER'), ('f8', 'BEAT 3 FIRST 16TH'), ('f9', 'BEAT 3 LATER'), ('f12', 'BEAT 4 FIRST 16TH'),
      ('f13', 'BEAT 4 LATER'), ('bar2_b1', 'BAR 2 BEAT 1 (32 STEPS)')]
ST = [('countin_b1', 'COUNT-IN BEAT 1'), ('countin_b2', 'COUNT-IN BEAT 2'), ('countin_b4', 'COUNT-IN BEAT 4'),
      ('rec_b1', 'REC ON THE DOWNBEAT'), ('rec_long', 'REC 64 STEPS BAR 3'), ('rec_other', 'ANOTHER TRACK ARMED'),
      ('long_64', '64 STEPS BAR 3 BEAT 2'), ('chain', 'CHAIN A-B STEP 71/128'), ('div_8', '1/8 TRACK CLOCK 2.2'),
      ('trip_16t', '16T TRACK CLOCK 3.2'), ('odd_12', '12 STEPS CLOCK 3.1'), ('song_home', 'SONG: HOME STRIP'),
      ('song_page', 'SONG PAGE'), ('song_tl', 'SONG TIMELINE'), ('ext_usb', 'EXT CLOCK USB'),
      ('bpm_turn', 'BPM TURNED'), ('msg', 'A MESSAGE'), ('notes_page', 'NOTES 7 REC'), ('oct_knob', 'OCT +2'),
      ('worst', 'LONG NAME BOX OCT KNOB')]
NAMES = {1: 'v1-pips', 2: 'v2-loop', 3: 'v3-pips-count', 4: 'v4-pulse', 5: 'v5-global-rule', 6: 'v6-whole-flash', 7: 'v3b-pips-of'}
for n, name in NAMES.items():
    sheet(name + '-beats.png', [v(n, s, l) for s, l in FR], scale=2)
    if n != 6:
        sheet(name + '-states.png', [v(n, s, l) for s, l in ST], scale=2)

# ---- one state across the looks
for st, lab in [('f0', 'downbeat'), ('chain', 'chain'), ('countin_b2', 'countin')]:
    sheet('compare-%s.png' % lab, [v(n, st, 'V%d %s' % (n, ['TODAY', 'PIPS', 'LOOP', 'PIPS+COUNT', 'PULSE',
                                                          'GLOBAL+RULE', 'WHOLE FLASH', 'PIPS+OF'][n])) for n in range(8)], scale=2)

# ---- the recommendation, whole screens
sheet('v3-screens.png', [v(7, 'rec_long', 'HOME REC 4-BAR LOOP'), v(7, 'countin_b2', 'COUNT-IN BEAT 2'),
                         v(7, 'song_page', 'SONG PAGE'), v(7, 'song_tl', 'SONG TIMELINE'),
                         v(7, 'notes_page', 'NOTES'), v(7, 'chain', 'HOME CHAIN A-B')], scale=1, crop=None, cols=3)
sheet('v3-vs-today-screens.png', [v(0, 'rec_long', 'TODAY'), v(7, 'rec_long', 'V3B'),
                                  v(0, 'song_page', 'TODAY'), v(7, 'song_page', 'V3B')], scale=1, crop=None, cols=4)
