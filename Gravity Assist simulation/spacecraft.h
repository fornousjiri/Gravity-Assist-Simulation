#pragma once

#include "raylib.h"

#include "planet.h"
#include "baseTypes.h"

class Spacecraft
{
public:

	Spacecraft(Vector2 startingLocation, float startingVelocity, float startingAngle, float* nUnitsWidthPtr, float* nUnitsHeightPtr, float* timeMultiplierPtr, Color color, Planet* planetPtr);

	void Update(float deltaSeconds);

	void Render();

	// getters

	Vector2 getWorldLocation() const;

private:

	// values

	Vector2 velocity;
	Vector2 worldLocation;

	Color spacecraftColor;

	float* nUnitsWidthPtr;
	float* nUnitsHeightPtr;

	float* timeMultiplierPtr;

	Planet* planetPtr;

	// methods

	TrianglePoints GetSpacecraftShapeTrianglePoints(float height) const;

};