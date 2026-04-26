#include "spacecraft.h"
#include <iostream>

#include "raymath.h"
#include <cmath>

#include "units.h"

Spacecraft::Spacecraft(Vector2 startingLocation, float startingVelocity, float startingAngle, float* nUnitsWidthPtr, float* nUnitsHeightPtr, float* timeMultiplierPtr, Color color, Planet* planetPtr)
{
	// value setting

	this->worldLocation = startingLocation;
	this->velocity =
	{
		toUnitsS(startingVelocity) * std::cos(PI * (startingAngle / 180)),
		toUnitsS(startingVelocity) * std::sin(PI * (startingAngle / 180))
	};

	this->nUnitsWidthPtr = nUnitsWidthPtr;
	this->nUnitsHeightPtr = nUnitsHeightPtr;

	this->timeMultiplierPtr = timeMultiplierPtr;

	this->spacecraftColor = color;

	this->planetPtr = planetPtr;
}

void Spacecraft::Update(float deltaSeconds)
{
	Vector2 directionToPlanet = Vector2Subtract(planetPtr->GetWorldlocation(), worldLocation);
	float distanceToPlanet = Vector2Length(directionToPlanet);
	float accelerationS = toUnitsS(planetPtr->GetGravityParameter() / std::pow(toKilometersS(distanceToPlanet), 2));
	Vector2 accelerationV = Vector2Scale(Vector2Scale(directionToPlanet, 1.0f / distanceToPlanet), accelerationS);
	velocity += accelerationV * deltaSeconds * *timeMultiplierPtr;
	worldLocation += velocity * deltaSeconds * *timeMultiplierPtr;
}

void Spacecraft::Render()
{
	DrawCircleV(toPixelsV(worldLocation, *nUnitsWidthPtr, *nUnitsHeightPtr), 10, spacecraftColor);
}

Vector2 Spacecraft::getWorldLocation() const
{
	return worldLocation;
}