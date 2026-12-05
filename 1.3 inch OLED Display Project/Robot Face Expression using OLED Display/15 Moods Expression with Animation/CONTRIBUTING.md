# Contributing

Thank you for considering a contribution to MOOD-BOT.

## Before changing code

1. Read `README.md`, `documentation/architecture.md` and `documentation/animation_guide.md`.
2. Use the modular sketch in `firmware/MOOD_BOT_V1/` as the development entry point.
3. Keep `MOOD_BOT_V1_MONOLITHIC_REFERENCE.ino` as a reference; do not silently replace it with an untested refactor.
4. Avoid blocking `delay()` calls in animation code. Use elapsed-time checks with `millis()`.
5. Keep a mood's facial expression stable during decorative effects unless the design explicitly calls for eye movement/winking. RADIANT is sparkles-only; LOVE pulses heart eyes; EXCITED moves the complete face without reshaping it; SAD moves tears; ANGRY animates side marks.

## Suggested workflow

1. Fork the repository.
2. Create a focused branch, for example `feature/add-sleep-animation` or `fix/oled-clipping`.
3. Make one logical change at a time.
4. Compile the sketch and test on the ESP32 + SH1106 hardware where possible.
5. Update documentation, screenshots and `CHANGELOG.md` when behaviour changes.
6. Open a pull request describing the change and evidence.

## Code conventions

- Use descriptive function and variable names.
- Keep pin numbers and timing configuration in `config.h`.
- Keep button handling in `button_input.*`, state transitions in `mood_manager.*`, animation state updates in `animation_engine.*`, and graphics in `robot_face.*`.
- Use fixed-width integer types where useful (`uint8_t`, `int8_t`).
- Avoid long blocking operations in `loop()`.
- Check display coordinates against 128 × 64 bounds.
- Do not add a new dependency without explaining why and documenting its version/license.

## Pull request checklist

- [ ] The project compiles with the documented environment.
- [ ] Existing 15 mood transitions still work.
- [ ] Button remains responsive while animations run.
- [ ] New animation is non-blocking.
- [ ] OLED graphics remain within 128 × 64 bounds.
- [ ] Screenshots or a short real-hardware video are attached when visuals change.
- [ ] README / relevant documentation and CHANGELOG are updated.
- [ ] No personal credentials, Wi-Fi passwords or private data are included.

## Bug reports

Use the Bug Report issue template. Include exact reproduction steps, actual and expected behaviour, board/OLED details, software versions, Serial Monitor output and photos/video where useful.
