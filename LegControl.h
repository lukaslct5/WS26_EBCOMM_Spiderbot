#pragma once

// Move one leg (1–6) through a preset motion. Throws on an invalid leg or I2C error.
// Dry run prints the same servo commands without opening the bus.
void moveLeg(int legNumber, bool dryRun = false);

// Each step alternates the swinging tripod. The sequence starts and ends in a neutral stance.
void walkForward(int stepCount, bool dryRun = false);
