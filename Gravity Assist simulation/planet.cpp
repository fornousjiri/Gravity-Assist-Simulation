#include "planet.h"
#include "raymath.h"

#include "units.h"

Planet::Planet(const std::string& planetName, Vector2 startingLocation, float* nUnitsWidthPtr, float* nUnitsHeightPtr, float* timeMultiplierPtr)
{
	worldLocation = startingLocation;

	this->nUnitsWidthPtr = nUnitsWidthPtr;
	this->nUnitsHeightPtr = nUnitsHeightPtr;

	this->timeMultiplierPtr = timeMultiplierPtr;

	PlanetData planetData = planetDatabase[planetName];
	// planet not found

	relativeRadius = toUnitsS(planetData.radius);
	relativeOrbitalVelocity = { toUnitsS(planetData.orbitalVelocity), 0 }; 

	gravityParameter = planetData.gravitationalParameter;

	planetColor = planetData.Color;
}

void Planet::Update(float deltaSeconds)
{
	// location update
	worldLocation += Vector2Scale(relativeOrbitalVelocity, (deltaSeconds * *timeMultiplierPtr));
}

void Planet::Render() 
{
	DrawCircleV(toPixelsV(worldLocation, *nUnitsWidthPtr, *nUnitsHeightPtr), toPixelsS(relativeRadius, *nUnitsWidthPtr), planetColor);
}

Vector2 Planet::GetWorldlocation() const
{
	return worldLocation;
}

double Planet::GetGravityParameter() const
{
	return gravityParameter;
}