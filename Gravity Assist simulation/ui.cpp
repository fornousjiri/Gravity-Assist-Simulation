#define _CRT_SECURE_NO_WARNINGS

#include "ui.h"
#include "raygui.h"
#include <cstdlib>   // atof

#include "planetDatabase.h"
#include "units.h"

#define SET_DEFAULT_STYLE() \
do { \
    GuiLoadStyleDefault(); \
    GuiSetStyle(DEFAULT, TEXT_SIZE, 60); \
} while (0)


MenuAction DrawMainMenu(float screenWidth, float screenHeight, MenuState& menuState)
{
    // static
	{
		// Main background rectangle
		GuiPanel(Rectangle{ 0.25f * screenWidth , 0.05f * screenHeight, screenWidth / 2, 0.9f * screenHeight }, NULL);

		GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(DARKBLUE));
		GuiPanel(Rectangle{ 0.026f * screenWidth , 0.2f * screenHeight, 0.2f * screenWidth, 0.6f * screenHeight }, NULL);
		SET_DEFAULT_STYLE();

		// Welcome text rectangle
		GuiLabel(Rectangle{ 0.27f * screenWidth, 0.09f * screenHeight, 0.5f * screenWidth, 0.03f * screenHeight }, "Welcome In The Gravity Assist Simulation!");
	}

	// Side panel dynamic

	{

		DrawText("Select body:", 0.059f * screenWidth, 0.24f * screenHeight, 50, BLACK);

		if (GuiDropdownBox(
			Rectangle{ 0.065f * screenWidth, 0.3f * screenHeight, 0.12f * screenWidth, 0.05f * screenHeight },
			"Venus;Earth;Jupiter;Neptune",
			&menuState.planetSelectIndex,
			menuState.planetSelectEdit
		))
		{
			snprintf(menuState.timeMultiplierText, sizeof(menuState.timeMultiplierText), "%.0f", planetDatabase[planetNames[menuState.planetSelectIndex]].timeMultiplier);
			menuState.planetSelectEdit = !menuState.planetSelectEdit;
			return MenuAction::SetValuesOnPlanetSelect;
		}
	}

    // Main panel dynamic

	// zoom Value setting
	{
		DrawText("Enter zoom:", 0.27f * screenWidth, 0.182f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.38f * screenWidth, 0.179f * screenHeight, 0.05f * screenWidth, 0.037f * screenHeight },
			menuState.zoomText,
			25,
			menuState.zoomEdit
		))
		{
			menuState.zoomEdit = !menuState.zoomEdit;
			menuState.zoom = (float)atof(menuState.zoomText);
			return MenuAction::SetZoom;
		}

		DrawText("%", 0.435f * screenWidth, 0.178f * screenHeight, 55, DARKGRAY);
	}

	// timeMultiplier setting
	{
		DrawText("Enter timeMultiplier:", 0.27f * screenWidth, 0.24f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.455f * screenWidth, 0.237f * screenHeight, 0.064f * screenWidth, 0.037f * screenHeight },
			menuState.timeMultiplierText,
			25,
			menuState.timeMultiplierEdit
		))
		{
			menuState.timeMultiplierEdit = !menuState.timeMultiplierEdit;
			return MenuAction::SetTimeMultiplier;
		}

		DrawText(TextFormat("Stored value: %.2f\n(X seconds fast)", (float)atof(menuState.timeMultiplierText)), 0.53f * screenWidth, 0.234f * screenHeight, 30, DARKGRAY);
	}

	// spacecraft initial speed setting
	{
		DrawText("Enter S.C. initial speed:", 0.27f * screenWidth, 0.34f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.48f * screenWidth, 0.337f * screenHeight, 0.05f * screenWidth, 0.037f * screenHeight },
			menuState.spacecraftInitialSpeedText,
			25,
			menuState.spacecraftInitialSpeedEdit
		))
		{
			menuState.spacecraftInitialSpeedEdit = !menuState.spacecraftInitialSpeedEdit;
			menuState.spacecraftInitialSpeed = (float)atof(menuState.spacecraftInitialSpeedText);
			return MenuAction::None;
		}

		DrawText(TextFormat("Stored value: %.2f (km/s)", menuState.spacecraftInitialSpeed) , 0.54f * screenWidth, 0.344f * screenHeight, 30, DARKGRAY);
	}

	// spacecraft initial angle setting
	{
		DrawText("Enter S.C. initial angle:", 0.27f * screenWidth, 0.41f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.476f * screenWidth, 0.407f * screenHeight, 0.05f * screenWidth, 0.037f * screenHeight },
			menuState.spacecraftInitialAngleText,
			25,
			menuState.spacecraftInitialAngleEdit
		))
		{
			menuState.spacecraftInitialAngleEdit = !menuState.spacecraftInitialAngleEdit;
			menuState.spacecraftInitialAngle = (float)atof(menuState.spacecraftInitialAngleText);
			return MenuAction::None;
		}

		DrawText(TextFormat("Stored value: %.2f (deg)", menuState.spacecraftInitialAngle) , 0.536f * screenWidth, 0.415f * screenHeight, 30, DARKGRAY);
	}

	// spacecraft initial distance from planet setting
	{
		DrawText("Enter S.C. initial distance\nfrom planets center:", 0.27f * screenWidth, 0.475f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.505f * screenWidth, 0.491f * screenHeight, 0.1f * screenWidth, 0.037f * screenHeight },
			menuState.spacecraftInitialDistanceFromPlanetCenterText,
			25,
			menuState.spacecraftInitialDistanceFromPlanetCenterEdit
		))
		{
			menuState.spacecraftInitialDistanceFromPlanetCenterEdit = !menuState.spacecraftInitialDistanceFromPlanetCenterEdit;
			menuState.spacecraftInitialDistanceFromPlanetCenter = (float)atof(menuState.spacecraftInitialDistanceFromPlanetCenterText);
			return MenuAction::None;
		}

		DrawText(TextFormat("Stored value:\n%.2f (km)", menuState.spacecraftInitialDistanceFromPlanetCenter) , 0.615f * screenWidth, 0.485f * screenHeight, 30, DARKGRAY);
	}

	// spacecraft initial position angle around planet setting
	{
		DrawText("Enter S.C. initial position\nangle around planet:", 0.27f * screenWidth, 0.57f * screenHeight, 40, BLACK);

		if (GuiTextBox(
			Rectangle{ 0.5f * screenWidth, 0.586f * screenHeight, 0.05f * screenWidth, 0.037f * screenHeight },
			menuState.spacecraftInitialPositionAngleAroundPlanetText,
			25,
			menuState.spacecraftInitialPositionAngleAroundPlanetEdit
		))
		{
			menuState.spacecraftInitialPositionAngleAroundPlanetEdit = !menuState.spacecraftInitialPositionAngleAroundPlanetEdit;
			menuState.spacecraftInitialPositionAngleAroundPlanet = (float)atof(menuState.spacecraftInitialPositionAngleAroundPlanetText);
			return MenuAction::None;
		}

		DrawText(TextFormat("Stored value:\n%.2f (deg)", menuState.spacecraftInitialPositionAngleAroundPlanet), 0.562f * screenWidth, 0.58f * screenHeight, 30, DARKGRAY);
	}
	// start simulation button
	if (GuiButton(Rectangle{ 0.4f * screenWidth, 0.85f * screenHeight, 0.2f * screenWidth, 0.05f * screenHeight }, "Start Simulation"))
		return MenuAction::StartSimulation;

	return MenuAction::None;
}

void DrawSimulationUI(float screenWidth, float screenHeight, MenuState& menuState) {
	// Simulation settings - zoom, timeMultiplier, planet name
	{
		DrawText(TextFormat("Zoom: %s%%", menuState.zoomText), 0.01f * screenWidth, 0.01f * screenHeight, 30, WHITE);
		DrawText(TextFormat("Time Multiplier: %s X", menuState.timeMultiplierText), 0.01f * screenWidth, 0.05f * screenHeight, 30, WHITE);
		DrawText(TextFormat("Planet: %s", planetNames[menuState.planetSelectIndex]), 0.01f * screenWidth, 0.09f * screenHeight, 30, WHITE);
	}
}