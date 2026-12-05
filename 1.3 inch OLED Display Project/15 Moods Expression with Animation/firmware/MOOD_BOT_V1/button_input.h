#pragma once

// Call once from setup().
void beginButtonInput();

// Returns true exactly once for each debounced press event.
bool consumeButtonPress();
