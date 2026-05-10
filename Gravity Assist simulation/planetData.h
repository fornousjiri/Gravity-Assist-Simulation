#pragma once
#include "raylib.h"

struct PlanetData
{
	double gravitationalParameter; // GM, where G is the gravitational constant and M is the mass of the planet, in Km^3 / s^2
	float radius; // in kilometers
	float orbitalVelocity; // in km/s
	Color Color;

	// default sim parameters
	float timeMultiplier;
};