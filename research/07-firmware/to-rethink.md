# To rethink later

Things the UI review (ui-review-2026-12.md) turned up that a small fix won't settle. Each needs its own design pass.
They are noted here so the review's batches don't patch them piecemeal.

## Recording (the owner, 2026-12-05)

A thorough rethink of recording's UI and UX is planned. Start from these:
- **Several armed tracks.** Since 1.4.1 several tracks can be armed at once (so MIDI IN records each on its channel),
  and REC on an armed track disarms all of them. The owner finds this confusing and unintuitive.
- **Which track is armed.** The header's REC ring is filled when the selected track is armed and outlined when another
  one is, without saying which. The review's P5a puts a REC circle in place of an armed track's number on its HOME
  lane as a stopgap.
- Arming while stopped starts the transport (live recording), except on NOTES' piano roll, where it arms step
  recording.

## The position in the header (the owner, 2026-12-05)

- **"1.2" (bar.beat) isn't intuitive.** It is the selected track's position, 16 steps a bar and 4 a beat. Its meaning
  and its look need a rethink.
- **A visible beat.** The owner would like the downbeat to flash (the review's P5, "the beat has no mark"). Decide it
  together with the position's new look.
