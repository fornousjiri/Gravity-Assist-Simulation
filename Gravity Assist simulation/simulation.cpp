#define _CRT_SECURE_NO_WARNINGS
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "raymath.h"

#include <iostream>
#include <memory>
#include <cstdlib>   // atof
#include <cmath>

#include "units.h"
#include "planet.h"
#include "spacecraft.h"
#include "baseTypes.h"
#include "ui.h"

int main() {

    #pragma region Initialization

    InitWindow(2300, 1300, "Gravity Assist Simulation");
    // InitWindow(1600, 900, "Gravity Assist Simulation");

    // waiting for initialization of window
    while(!IsWindowReady()) {} 

    float screenWidth = float(GetScreenWidth());
    float screenHeight = float(GetScreenHeight());

    float nUnitsWidth = 500.0f;
    float nUnitsHeight = nUnitsWidth * (screenHeight / screenWidth);

    float timeMultiplier = 3500.0f; // time speed: n seconds faster

    std::unique_ptr<Planet> planet;

    std::unique_ptr<Spacecraft> spacecraft;

    SimulationState simulationState = SimulationState::InitSettingWindow;

    MenuState menuState;

    MenuAction action = MenuAction::None;

    #pragma endregion

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        # pragma region Input

        // input in simulation

        if (simulationState == SimulationState::Simulation)
        {
			// zoom input

            if (IsKeyDown(KEY_W) && menuState.zoom < 100)
            {
                // setting zoom values
				menuState.zoom += dt * (IsKeyDown(KEY_LEFT_SHIFT) ? 15.0f : 6.0f);
				snprintf(menuState.zoomText, sizeof(menuState.zoomText), "%.0f", menuState.zoom);

				// calculating new nUnits values based on new zoom
                nUnitsWidth = toUnitsS(planetDatabase[planetNames[menuState.planetSelectIndex]].radius * (100.0f / menuState.zoom));
                nUnitsHeight = nUnitsWidth * (screenHeight / screenWidth);
            }

            if (IsKeyDown(KEY_S) && menuState.zoom > 0)
            {
                // setting zoom values
                menuState.zoom -= dt * (IsKeyDown(KEY_LEFT_SHIFT) ? 15.0f : 6.0f);
                if (menuState.zoom < 0) menuState.zoom = 0;
                snprintf(menuState.zoomText, sizeof(menuState.zoomText), "%.0f", menuState.zoom);

                // calculating new nUnits values based on new zoom
                nUnitsWidth = toUnitsS(planetDatabase[planetNames[menuState.planetSelectIndex]].radius * (100.0f / menuState.zoom));
                nUnitsHeight = nUnitsWidth * (screenHeight / screenWidth);
			}
        }

        # pragma endregion

        // Update
        switch (simulationState)
        {
            case SimulationState::InitSettingWindow:
            {
                // performing main menu button actions
                switch (action)
                {
                case MenuAction::StartSimulation:
                {
                    // setting simulation values
                    planet = std::make_unique<Planet>(planetNames[menuState.planetSelectIndex], Vector2{0.0f, 0.0f}, &nUnitsWidth, &nUnitsHeight, &timeMultiplier);
                    spacecraft = std::make_unique<Spacecraft>
                    (
						Vector2Add(
                            planet->GetWorldlocation(), 
                            {
                                toUnitsS(menuState.spacecraftInitialDistanceFromPlanetCenter) * std::cos(DEG2RAD * menuState.spacecraftInitialPositionAngleAroundPlanet),
                                toUnitsS(menuState.spacecraftInitialDistanceFromPlanetCenter) * std::sin(DEG2RAD * menuState.spacecraftInitialPositionAngleAroundPlanet)
                            }
                        ),
                        menuState.spacecraftInitialSpeed, menuState.spacecraftInitialAngle, 
                        &nUnitsWidth, &nUnitsHeight, &timeMultiplier, BLUE, planet.get()
                    );

                    // starting simulation
                    simulationState = SimulationState::Simulation;
                } break;

                case MenuAction::SetZoom:
                {
                    nUnitsWidth = toUnitsS(planetDatabase[planetNames[menuState.planetSelectIndex]].radius * (100.0f / (float)atof(menuState.zoomText)));
                    nUnitsHeight = nUnitsWidth * (screenHeight / screenWidth);
                } break;

                case MenuAction::SetTimeMultiplier:
                {
                    timeMultiplier = (float)atof(menuState.timeMultiplierText);
				} break;

                case MenuAction::SetValuesOnPlanetSelect:
                {
                    nUnitsWidth = toUnitsS(planetDatabase[planetNames[menuState.planetSelectIndex]].radius * (100.0f / (float)atof(menuState.zoomText)));
                    nUnitsHeight = nUnitsWidth * (screenHeight / screenWidth);
                    timeMultiplier = (float)atof(menuState.timeMultiplierText);
				} break;

                case MenuAction::None:
                    break;
                }
            } break;

            case SimulationState::Simulation:
            {
                planet->Update(dt);
                spacecraft->Update(dt);

            } break;
        }

        // rendering
        switch (simulationState)
        {
            case SimulationState::InitSettingWindow:
            {
                BeginDrawing();
                ClearBackground(BLACK);

                GuiSetStyle(DEFAULT, TEXT_SIZE, 60);

                // drawing main menu
                action = DrawMainMenu(screenWidth, screenHeight, menuState);

                EndDrawing();
            } break;

            case SimulationState::Simulation:
            {
                BeginDrawing();
                ClearBackground(BLACK);

                planet->Render();
                spacecraft->Render();

				DrawSimulationUI(screenWidth, screenHeight, menuState);

                EndDrawing();
            } break;
        }
    }

    CloseWindow();
}