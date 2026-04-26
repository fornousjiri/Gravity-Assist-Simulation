#include "planetDatabase.h"

std::map<std::string, PlanetData> planetDatabase =
{
    { "Earth", { 3.986004418e5, 6371.0f, 29.78f, BLUE} },
    { "Jupiter",  { 1.266e8, 69911.0f, 13.0f, ORANGE} }
};