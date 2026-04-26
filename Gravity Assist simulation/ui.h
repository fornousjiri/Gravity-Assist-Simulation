#pragma once

enum class MenuAction {
    None,
    StartSimulation
};

MenuAction DrawMainMenu(float screenWidth, float screenHeight);