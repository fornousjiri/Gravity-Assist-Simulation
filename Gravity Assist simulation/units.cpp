#include "units.h"

float toUnitsS(float kilometers)
{
	return kilometers / 1000;
}

float toKilometersS(float units)
{
	return units * 1000;
}

Vector2 toPixelsV(Vector2 units, float nUnitsWidth, float nUnitsHeight)
{
	return
	{
		(GetScreenWidth() / 2) + (GetScreenWidth() * units.x) / (2 * nUnitsWidth),
		(GetScreenHeight() / 2) - (GetScreenHeight() * units.y) / (2 * nUnitsHeight)
	};
}

float toPixelsS(float units, float nUnitsWidth)
{
	return (GetScreenWidth() * units) / (2 * nUnitsWidth);
}