#pragma once

#include "config.h"

void resetAnimations(unsigned long now);

// Updates only animation state. Returns true when a new frame must be rendered.
bool updateAnimations(Mood mood, unsigned long now);

const AnimationState& getAnimationState();
