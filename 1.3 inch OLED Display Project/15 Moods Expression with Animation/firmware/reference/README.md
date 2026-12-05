# Monolithic reference firmware

`MOOD_BOT_V1_MONOLITHIC_REFERENCE/MOOD_BOT_V1_MONOLITHIC_REFERENCE.ino` is the single-file integrated reference sketch retained for comparison and recovery.

It is outside `firmware/MOOD_BOT_V1/` intentionally. Arduino IDE combines `.ino` files located in the same sketch folder; keeping the reference in a separate folder prevents it from being compiled together with the modular main sketch.

For normal development, open `firmware/MOOD_BOT_V1/MOOD_BOT_V1.ino`.
