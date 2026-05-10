#pragma once

#include "raylib.h"

float toUnitsS(float kilometers); // scalar

float toKilometersS(float units); // scalar

Vector2 toPixelsV(Vector2 units, float nUnitsWidth, float nUnitsHeight); // vector

Vector2 fromPixelstoUnitsV(Vector2 pixels, float nUnitsWidth, float nUnitsHeight); // vector

float toPixelsS(float units, float nUnitsWidth);