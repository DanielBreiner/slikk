#!/bin/sh
set -e
R=$(cd "$(dirname "$0")/../../../../.." && pwd)
C=$R/build/design/current
P=$R/build/design/proto-signs
O=$R/research/07-firmware/design/recording/img
S=$(dirname "$0")/sheet.py
f() { for i in "$@"; do printf '%s/SKIFF_scene_%s.ppm ' "$C" "$i"; done; }
python3 $S $O/current-header.png 4 2 $(f head_play_rec head_rec_other rec_home_ready rec_home_multi_ready)
python3 $S $O/current-marks.png 4 2 $(f rec_home_multi rec_home_multi_ready mixer rec_mixer_ready)
python3 $S $O/current-which.png 3 2 $(f rec_home_multi_other six_home six_mixer)
python3 $S $O/current-step.png 4 2 $(f rec_roll_step rec_roll_step_msg rec_roll_live rec_grid_live)
python3 $S $O/current-countin.png 3 2 $(f countin countin_2bars rec_countin_multi)
python3 $S $O/current-take.png 3 2 $(f hint_free_take take_box take_partial rec_take_no free_take free_take_turned)
python3 $S $O/current-motion.png 3 2 $(f motion_rec rec_motion_card motion_card)
python3 $S $O/current-layer.png 3 2 $(f layer_rec layer_rec_set shift_home)
python3 $S $O/current-undo.png 2 2 $(f rec_undo about_rec)
cd $R
python3 tools/screens/compare.py $C $P $O/proto-header.png scene_head_play_rec scene_rec_home_ready scene_rec_home_multi scene_rec_home_multi_other
python3 tools/screens/compare.py $C $P $O/proto-step.png scene_rec_roll_step scene_rec_roll_live scene_rec_countin_multi scene_mixer
