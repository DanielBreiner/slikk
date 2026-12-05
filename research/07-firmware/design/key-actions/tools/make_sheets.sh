#!/bin/sh
# The document's pictures from the renders in build/ka (tools/render.py 0 1 2 3 4 5 6, 2 -- -DKA_GLO_MOVE=1 and 6 -- -DKA_EDIT_ROWS=1, with
# patches/key-actions.patch applied). Run from the repository's root.
set -e
D=research/07-firmware/design/key-actions
S="python3 $D/tools/sheet.py build/ka"
I=$D/img
# today (k0 = the firmware as it is, the same renderer; but its SHIFT map is D2's: the patch carries D2. Today's
# SHIFT map: build/screens/ppm, tools/screens/library.py on the firmware without the patch)
$S $I/today-name.png --cols 3 k0/ppm:scene_name_user k0/ppm:scene_name_typing k0/ppm:scene_name_123
$S $I/today-layers.png --cols 4 k0/ppm:scene_perform_peek k0/ppm:scene_layer_glo_active k0/ppm:scene_layer_scl_active \
   k0/ppm:scene_layer_edit_peek k0/ppm:scene_layer_seq_tools k0/ppm:scene_layer_seq_tools_drum \
   k0/ppm:scene_layer_rec_set k0/ppm:scene_layer_perform_scenes
$S $I/today-notes.png --cols 4 k0/ppm:scene_drum k0/ppm:scene_drum_lock_held k0/ppm:scene_notes_pick $PWD/build/screens/ppm:shift_analog_notes
$S $I/today-footers.png --cols 2 --crop 211:240 k0/ppm:scene_name_user k0/ppm:scene_perform_peek k0/ppm:scene_layer_glo_active \
   k0/ppm:scene_layer_scl_active k0/ppm:scene_layer_edit_peek k0/ppm:scene_layer_seq_tools k0/ppm:scene_drum \
   k0/ppm:scene_layer_perform_scenes
# the concepts on the hard cases
$S $I/name-concepts.png --cols 3 k0/ppm:scene_name_typing k1/ppm:scene_name_typing k2/ppm:scene_name_typing \
   k3/ppm:scene_name_typing k1/ppm:scene_name_123 k2/ppm:scene_name_123
$S $I/drum-concepts.png --cols 3 k0/ppm:scene_drum k1/ppm:scene_drum k4/ppm:scene_drum
$S $I/fx-concepts.png --cols 4 k0/ppm:scene_perform_held k1/ppm:scene_perform_held k2/ppm:scene_perform_held \
   k4/ppm:scene_perform_held
$S $I/glo-concepts.png --cols 4 k0/ppm:scene_layer_glo_active k1/ppm:scene_layer_glo_active k2/ppm:scene_layer_glo_active \
   k2_ka_glo_move/ppm:scene_layer_glo_active
$S $I/zoom-concepts.png --cols 4 k0/ppm:scene_layer_scl_active k3/ppm:scene_layer_scl_active k0/ppm:scene_layer_rec_set \
   k3/ppm:scene_layer_rec_set
$S $I/shift-concepts.png --cols 3 $PWD/build/screens/ppm:shift_analog_notes k0/ppm:shift_analog_notes k1/ppm:shift_analog_notes \
   k1/ppm:shift_analog_env k1/ppm:shift_drum_lanes k1/ppm:scene_shift_song
# round 2, the one map (tools/render.py 5): today | round 1 | round 2
$S $I/r2-name.png --cols 4 k0/ppm:scene_name_typing k2/ppm:scene_name_typing k5/ppm:scene_name_typing k5/ppm:scene_name_123
$S $I/r2-drum.png --cols 3 k0/ppm:scene_drum k1/ppm:scene_drum k5/ppm:scene_drum
$S $I/r2-fx.png --cols 3 k0/ppm:scene_perform_held k2/ppm:scene_perform_held k5/ppm:scene_perform_held
$S $I/r2-glo.png --cols 3 k0/ppm:scene_layer_glo_active k2_ka_glo_move/ppm:scene_layer_glo_active k5/ppm:scene_layer_glo_active
$S $I/r2-edit.png --cols 3 k0/ppm:scene_layer_edit_peek k5/ppm:scene_layer_edit_peek k5/ppm:scene_layer_edit_active
$S $I/r2-shift.png --cols 4 $PWD/build/screens/ppm:shift_analog_notes k5/ppm:shift_analog_notes k5/ppm:scene_shift_song \
   k5/ppm:shift_drum_lanes
# round 3, octave rows, tap again, ticks (tools/render.py 6): today | round 2 | round 3
$S $I/r3-edit.png --cols 4 k0/ppm:scene_layer_edit_peek k5/ppm:scene_layer_edit_peek \
   k6_ka_edit_rows/ppm:scene_layer_edit_peek k6/ppm:scene_layer_edit_peek
$S $I/r3-name.png --cols 4 k0/ppm:scene_name_typing k5/ppm:scene_name_typing k6/ppm:scene_name_typing k6/ppm:scene_name_123
$S $I/r3-fx.png --cols 3 k0/ppm:scene_perform_held k5/ppm:scene_perform_held k6/ppm:scene_perform_held
$S $I/r3-glo.png --cols 3 k0/ppm:scene_layer_glo_active k5/ppm:scene_layer_glo_active k6/ppm:scene_layer_glo_active
$S $I/r3-drum.png --cols 4 k0/ppm:scene_drum k5/ppm:scene_drum k6/ppm:scene_drum k6/ppm:scene_drum_lock_held
$S $I/r3-shift.png --cols 3 k5/ppm:shift_analog_notes k6/ppm:shift_analog_notes k6/ppm:scene_shift_song
