# Firmware Architecture

The firmware is split by responsibility so future contributors can add a mood or an effect without editing one very large sketch.

```text
MOOD_BOT_V1.ino
  ├── button_input        -> debounced press event
  ├── mood_manager        -> current mood and next mood
  ├── animation_engine   -> non-blocking animation state updates
  └── robot_face          -> render base face and mood effects
```

## Module responsibilities

| Module | Files | Responsibility |
|---|---|---|
| Configuration | `config.h` | Pins, timing constants, Mood enum, AnimationState |
| Entry point | `MOOD_BOT_V1.ino` | `setup()`, `loop()`, orchestration and serial status |
| Mood manager | `mood_manager.h/.cpp` | Current mood, sequence and mood labels |
| Button input | `button_input.h/.cpp` | GPIO setup, debouncing and one-shot press events |
| Animation engine | `animation_engine.h/.cpp` | Animation state and `millis()`-based update scheduling |
| Face renderer | `robot_face.h/.cpp` | OLED initialization, facial drawing and effect rendering |

## Render scheduling

The animation engine updates state and returns whether a new frame is needed. The main loop then calls the renderer once for that loop pass. The renderer owns the U8g2 display instance. This separation reduces duplicate draw calls when multiple timers become due in the same pass.

## Adding a mood

1. Add the new mood to `Mood` in `config.h` before `MOOD_COUNT`.
2. Add its display name in `mood_manager.cpp` at the matching index.
3. Add its base eye expression to `drawMoodEyes()` in `robot_face.cpp`.
4. Add its mouth expression to `drawMouth()`.
5. Add an overlay renderer if needed and call it from `renderRobotFace()`.
6. Add any state fields and non-blocking update logic in `AnimationState` / `animation_engine.cpp`.
7. Update documentation and the mood screenshot checklist.
8. Compile and test every existing mood after the change; confirm button response remains reliable during the new animation.

Keep mood-specific drawing out of the main `.ino` file. Do not add long `delay()` calls to animation logic.

## Monolithic reference

The previously integrated one-file firmware is retained under `firmware/reference/MOOD_BOT_V1_MONOLITHIC_REFERENCE/`. It is separate from the active sketch directory so Arduino IDE does not combine its `.ino` with the modular `.ino`.
