#!/bin/sh
# The document's pictures from the renders in build/ka (tools/render.py 0 1 2 3 4 5 6 7 8, 2 -- -DKA_GLO_MOVE=1 and 6 -- -DKA_EDIT_ROWS=1, with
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
# round 4 (tools/render.py 7): today | round 3 | round 4
$S $I/r4-edit.png --cols 4 k0/ppm:scene_layer_edit_peek k6_ka_edit_rows/ppm:scene_layer_edit_peek \
   k7/ppm:scene_layer_edit_peek k7/ppm:scene_layer_edit_active
$S $I/r4-name.png --cols 4 k0/ppm:scene_name_typing k6/ppm:scene_name_typing k7/ppm:scene_name_typing k7/ppm:scene_name_123
$S $I/r4-fx.png --cols 3 k0/ppm:scene_perform_held k6/ppm:scene_perform_held k7/ppm:scene_perform_held
$S $I/r4-glo.png --cols 3 k0/ppm:scene_layer_glo_active k6/ppm:scene_layer_glo_active k7/ppm:scene_layer_glo_active
$S $I/r4-drum.png --cols 4 k0/ppm:scene_drum k5/ppm:scene_drum k6/ppm:scene_drum k7/ppm:scene_drum
$S $I/r4-shift.png --cols 4 k7/ppm:shift_analog_notes k7/ppm:scene_shift_song k7/ppm:shift_analog_feel k7/ppm:shift_analog_arp
$S $I/r4-more.png --cols 4 k7/ppm:scene_layer_scl_active k7/ppm:scene_layer_rec_set k7/ppm:scene_layer_seq_tools \
   k7/ppm:scene_layer_seq_tools_drum
# round 5 (tools/render.py 8): today | round 4 | round 5
$S $I/r5-name.png --cols 4 k0/ppm:scene_name_typing k7/ppm:scene_name_typing k8/ppm:scene_name_typing k8/ppm:scene_name_123
$S $I/r5-edit.png --cols 4 k0/ppm:scene_layer_edit_peek k7/ppm:scene_layer_edit_peek k8/ppm:scene_layer_edit_peek \
   k8/ppm:scene_layer_edit_active
$S $I/r5-fx.png --cols 3 k0/ppm:scene_perform_held k7/ppm:scene_perform_held k8/ppm:scene_perform_held
$S $I/r5-glo.png --cols 3 k0/ppm:scene_layer_glo_active k7/ppm:scene_layer_glo_active k8/ppm:scene_layer_glo_active
$S $I/r5-sel.png --cols 3 k0/ppm:scene_layer_scl_active k7/ppm:scene_layer_scl_active k8/ppm:scene_layer_scl_active
$S $I/r5-seq.png --cols 3 k0/ppm:scene_layer_seq_tools k7/ppm:scene_layer_seq_tools k8/ppm:scene_layer_seq_tools
$S $I/r5-seq-drum.png --cols 3 k0/ppm:scene_layer_seq_tools_drum k7/ppm:scene_layer_seq_tools_drum \
   k8/ppm:scene_layer_seq_tools_drum
# compare/: before (today) | after (the recommended design, round 5; REC stays as today: its own design document)
C=$D/compare/img
T=$PWD/build/screens/ppm
mkdir -p $C
P() { $S $C/$1.png --cols 2 k0/ppm:$2 k8/ppm:$3; }
P name-user scene_name_typing scene_name_typing
P name-project scene_name_123 scene_name_123
P edit scene_layer_edit_peek scene_layer_edit_peek
P edit-fm6 scene_layer_edit_active scene_layer_edit_active
P fx scene_perform_held scene_perform_held
P glo scene_layer_glo_active scene_layer_glo_active
P drum scene_drum scene_drum
P drum-held scene_drum_lock_held scene_drum_lock_held
P sel scene_layer_scl_active scene_layer_scl_active
P seq scene_layer_seq_tools scene_layer_seq_tools
P seq-drum scene_layer_seq_tools_drum scene_layer_seq_tools_drum
for s in shift_analog_notes scene_shift_song shift_analog_feel shift_analog_pattern shift_analog_arp shift_home shift_drum_lanes; do
  $S $C/shift-$(echo $s | sed 's/^shift_analog_//;s/^scene_shift_//;s/^shift_//;s/_/-/g').png --cols 2 $T:$s k8/ppm:$s
done
