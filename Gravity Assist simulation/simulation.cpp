#define _CRT_SECURE_NO_WARNINGS
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <iostream>
#include <memory>

#include "planet.h"
#include "spacecraft.h"
#include "baseTypes.h"

int main() {

    InitWindow(2300, 1300, "Gravity Assist Simulation");
    // InitWindow(1600, 900, "Gravity Assist Simulation");

    // waiting for initializatipn of window
    WaitTime(1);

    float nUnitsWidth = 500.0f;
    float nUnitsHeight = nUnitsWidth * (float(GetScreenHeight()) / float(GetScreenWidth()));

    float timeMultiplier = 2500.0f; // time speed: n seconds faster

    std::unique_ptr<Planet> planet;

    std::unique_ptr<Spacecraft> spacecraft;

    SimulationState simulationState = SimulationState::InitSettingWindow;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Update
        switch (simulationState)
        {
            case SimulationState::InitSettingWindow:
            {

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
            GuiPanel(Rectangle{ 500, 50, 1280, 1200 }, NULL);
            GuiLabel(Rectangle{ 600, 100, 1400, 30 }, "Welcome In The Gravity Assist Simulation!");

            if (GuiButton(Rectangle{ 600, 600, 800, 70 }, "Start Simulation"))
            {
                // setting simulation values
                planet = std::make_unique<Planet>("Jupiter", Vector2{ -400.0f, 0.0f }, &nUnitsWidth, &nUnitsHeight, &timeMultiplier);
                spacecraft = std::make_unique<Spacecraft>(Vector2{ -500.0f, -200.0f }, 15.0f, 90.0f, &nUnitsWidth, &nUnitsHeight, &timeMultiplier, BLUE, planet.get());

                // starting simulation
                simulationState = SimulationState::Simulation;
            }

            EndDrawing();
        } break;

        case SimulationState::Simulation:
        {
            BeginDrawing();
            ClearBackground(BLACK);

            planet->Render();
            spacecraft->Render();

            EndDrawing();
        } break;
        }
    }

    CloseWindow();
}