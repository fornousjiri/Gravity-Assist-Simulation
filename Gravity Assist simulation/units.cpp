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

Vector2 fromPixelstoUnitsV(Vector2 pixels, float nUnitsWidth, float nUnitsHeight)
{
	return
	{
		((pixels.x - (GetScreenWidth() / 2)) / (GetScreenWidth() / 2)) * (nUnitsWidth) / 2,
		( -(pixels.y - (GetScreenHeight() / 2)) / (GetScreenHeight() / 2)) * (nUnitsHeight) / 2
	};
}

float toPixelsS(float units, float nUnitsWidth)
{
	return (GetScreenWidth() * units) / (2 * nUnitsWidth);
}