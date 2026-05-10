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

Vector2 Spacecraft::getWorldLocation() const
{
	return worldLocation;
}

TrianglePoints Spacecraft::GetSpacecraftShapeTrianglePoints(float height) const
{
	Vector2 a = {
		 worldLocation.x + ((2.0f / 3.0f) * height * std::cos(std::atan2(velocity.y, velocity.x))),
		 worldLocation.y + ((2.0f / 3.0f) * height * std::sin(std::atan2(velocity.y, velocity.x)))
	};

	Vector2 b = {
		 worldLocation.x + ((1.0f / 3.0f) * height * std::cos(std::atan2(velocity.y, velocity.x) + (2.0f / 3.0f) * PI)),
		 worldLocation.y + ((1.0f / 3.0f) * height * std::sin(std::atan2(velocity.y, velocity.x) + (2.0f / 3.0f) * PI))
	};

	Vector2 c = {
		 worldLocation.x + ((1.0f / 3.0f) * height * std::cos(std::atan2(velocity.y, velocity.x) + (4.0f / 3.0f) * PI)),
		 worldLocation.y + ((1.0f / 3.0f) * height * std::sin(std::atan2(velocity.y, velocity.x) + (4.0f / 3.0f) * PI))
	};

	return { a, b, c };
}

void Spacecraft::Update(float deltaSeconds)
{
	Vector2 directionToPlanet = Vector2Subtract(planetPtr->GetWorldlocation(), this->worldLocation);
	float distanceToPlanet = Vector2Length(directionToPlanet);
	float accelerationS = toUnitsS(planetPtr->GetGravityParameter() / std::pow(toKilometersS(distanceToPlanet), 2));
	Vector2 accelerationV = Vector2Scale(Vector2Scale(directionToPlanet, 1.0f / distanceToPlanet), accelerationS);
	velocity += accelerationV * deltaSeconds * *timeMultiplierPtr;
	worldLocation += velocity * deltaSeconds * *timeMultiplierPtr;
}

void Spacecraft::Render()
{
	TrianglePoints trianglePoints = GetSpacecraftShapeTrianglePoints(0.03f * *nUnitsWidthPtr);
	DrawTriangle(
		toPixelsV(trianglePoints.a, *nUnitsWidthPtr, *nUnitsHeightPtr),
		toPixelsV(trianglePoints.b, *nUnitsWidthPtr, *nUnitsHeightPtr),
		toPixelsV(trianglePoints.c, *nUnitsWidthPtr, *nUnitsHeightPtr),
	spacecraftColor);
}