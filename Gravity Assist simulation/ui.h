#pragma once

enum class MenuAction {
    None,
    SetZoom,
	SetTimeMultiplier,
	SetSpacecraftInitialSpeed,
	SetSpacecraftInitialAngle,
	SetValuesOnPlanetSelect,
    StartSimulation
};

struct MenuState {
	int planetSelectIndex = 0;
	bool planetSelectEdit = false;

    char zoomText[32] = "20";
    bool zoomEdit = false;
	float zoom = 20.0f;

	char timeMultiplierText[32] = "2000";
	bool timeMultiplierEdit = false;

	char spacecraftInitialSpeedText[32] = "15";
	bool spacecraftInitialSpeedEdit = false;
	float spacecraftInitialSpeed = 15.0f;

	char spacecraftInitialAngleText[32] = "90";
	bool spacecraftInitialAngleEdit = false;
	float spacecraftInitialAngle = 90.0f;

	char spacecraftInitialDistanceFromPlanetCenterText[32] = "200000";
	bool spacecraftInitialDistanceFromPlanetCenterEdit = false;
	float spacecraftInitialDistanceFromPlanetCenter = 200000.0f;

	char spacecraftInitialPositionAngleAroundPlanetText[32] = "225";
	bool spacecraftInitialPositionAngleAroundPlanetEdit = false;
	float spacecraftInitialPositionAngleAroundPlanet = 225.0f;
};

MenuAction DrawMainMenu(float screenWidth, float screenHeight, MenuState& menuState);

void DrawSimulationUI(float screenWidth, float screenHeight, MenuState& menuState);