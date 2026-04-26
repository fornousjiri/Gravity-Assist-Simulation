#pragma once

#include "planetDatabase.h"
#include "raylib.h"

class Planet
{
public:

	// methods

	Planet(const std::string& planetName, Vector2 startingLocation, float* nUnitsWidthPtr, float* nUnitsHeightPtr, float* timeMultiplierPtr);

	void Update(float deltaSeconds);

	void Render();

	// values

	// getters

	Vector2 GetWorldlocation() const;

	double GetGravityParameter() const;

	// setters

	

private:

	float relativeRadius;
	Vector2 relativeOrbitalVelocity;

	Vector2 worldLocation;

	double gravityParameter;

	Color planetColor;

	float* nUnitsWidthPtr;
	float* nUnitsHeightPtr;

	float* timeMultiplierPtr;

};
