#include "planetDatabase.h"

std::map<std::string, PlanetData> planetDatabase =
{
    { "Earth", { 3.986004418e5, 6371.0f, 29.78f, BLUE, 1000.0f} },
    { "Jupiter",  { 1.266e8, 69911.0f, 13.0f, ORANGE, 2000.0f} }
};

const char* planetNames[] =
{
    "Venus",
    "Earth",
    "Jupiter",
    "Neptune"
};