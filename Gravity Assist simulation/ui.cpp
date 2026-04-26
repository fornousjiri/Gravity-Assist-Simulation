#include "ui.h"
#include "raygui.h"

MenuAction DrawMainMenu(float screenWidth, float screenHeight)
{
	// static

    // background rectangle
    GuiPanel(Rectangle{ 0.25f * screenWidth , 0.05f * screenHeight, screenWidth / 2, 0.9f * screenHeight}, NULL);

    // Welcome text rectangle
    GuiLabel(Rectangle{ 0.27f * screenWidth, 0.09f * screenHeight, 0.5f * screenWidth, 0.03f * screenHeight}, "Welcome In The Gravity Assist Simulation!");

	// dynamic

    // start simulation button
	if (GuiButton(Rectangle{ 0.4f * screenWidth, 0.85f * screenHeight, 0.2f * screenWidth, 0.05f * screenHeight }, "Start Simulation"))
		return MenuAction::StartSimulation;
}