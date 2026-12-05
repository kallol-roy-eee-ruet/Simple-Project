# Animation Guide

## Design rules

- Keep the base eye/mouth expression stable unless the mood's approved design explicitly requires eye movement or a wink.
- RADIANT uses sparkles only; its eye and mouth expression remain fixed.
- LOVE pulses the size of its heart-shaped eyes.
- EXCITED moves the complete face together; the expression geometry remains fixed during the bounce.
- SAD moves tears; the base face expression remains fixed.
- ANGRY changes side vibration marks; the base face expression remains fixed.
- Use elapsed-time checks (`millis()`) instead of blocking delays.
- Update animation state first; let the renderer draw the frame.

## Current effects

| Mood | Effect | Main state fields |
|---|---|---|
| HAPPY | Natural blink | `isBlinking`, `blinkFrame` |
| CHEERFUL | Floating bubbles | `cheerfulBubbleFrame` |
| EXCITED | Vertical bounce | `excitedBounceFrame`, `excitedYOffset` |
| RADIANT | Sparkles | `sparkleFrame` |
| REFRESHED | Rising arrows | `refreshedWaveFrame` |
| ENJOYING | Music notes | `enjoyingNoteFrame` |
| CARING | Floating hearts | `caringHeartFrame` |
| SMIRK | Eye glint | `smirkGlintFrame` |
| LOVE | Heart-eye pulse | `heartScale`, `lovePulseFrame` |
| PLAYFUL | Alternating wink | `playfulWinkActive`, wink timestamps |
| CONFIDENT | Eye glint | `confidentGlintFrame` |
| CURIOUS | Left/right pupils | `curiousLookingRight` |
| PEACEFUL | Floating Z marks | `peacefulZFrame` |
| SAD | Falling tears | `sadTearFrame` |
| ANGRY | Vibration marks | `angryShakeFrame` |

## Timing values

Initial intervals are centralized in `animation_engine.cpp` and `config.h`. Adjust them only after viewing the result on the actual 128 × 64 display. Record significant timing changes in `CHANGELOG.md` and `documentation/testing_results.md`.
