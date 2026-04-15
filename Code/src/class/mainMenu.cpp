#include "variables.hpp"

MainMenu::MainMenu(const char *gameLabel, const char *gameTitleFontPath)
{
    TextCopy(gameTitle, gameLabel);
    titleFont = LoadFont(gameTitleFontPath);

    if (!IsFontValid(titleFont))
    {
        cout << "Font used on title not valid" << endl;
    }

    showPOPUP = false;
    POPUP.x = 50;
    POPUP.y = 50;

    // start button
    Start.title = "START";
    Start.fontSize = 20;
    Start.spacing = 1.5;
    Vector2 startMeasures = MeasureTextEx(globalFont, Start.title, Start.fontSize, Start.spacing);
    Start.bg = {30, 120, startMeasures.x, startMeasures.y};

    // option button
    About.title = "ABOUT";
    About.fontSize = Start.fontSize;
    About.spacing = Start.spacing;
    Vector2 aboutMeasures = MeasureTextEx(globalFont, About.title, About.fontSize, About.spacing);
    About.bg = {30, Start.bg.y + 30, aboutMeasures.x, aboutMeasures.y};

    // quit button
    Quit.title = "EXIT";
    Quit.fontSize = About.fontSize;
    Quit.spacing = About.spacing;
    Vector2 quitMeasures = MeasureTextEx(globalFont, Quit.title, Quit.fontSize, Quit.spacing);
    Quit.bg = {30, About.bg.y + 30, quitMeasures.x, quitMeasures.y};
}

void MainMenu::update()
{
    Vector2 mousePosition = GetMousePosition();
    if (!showPOPUP)
    {

        if (CheckCollisionPointRec(mousePosition, Start.bg))
        {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                gState = LOADING;
            }
        }
        else if (CheckCollisionPointRec(mousePosition, About.bg))
        {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                showPOPUP = true;
        }
        else if (CheckCollisionPointRec(mousePosition, Quit.bg))
        {

            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                gState = EXIT;
        }
        else
        {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }
    }
    else
    {
        POPUP.width = winWidth - POPUP.x * 2;
        POPUP.height = winHeight - POPUP.y * 2;
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            showPOPUP = false;
    }
}

void MainMenu::draw()
{
    DrawTextEx(titleFont, (const char *)gameTitle, {20, 20}, 50, 1, WHITE);

    DrawTextEx(globalFont, Start.title, Vector2{Start.bg.x, Start.bg.y}, Start.fontSize, Start.spacing, WHITE);
    DrawTextEx(globalFont, About.title, Vector2{About.bg.x, About.bg.y}, About.fontSize, About.spacing, WHITE);
    DrawTextEx(globalFont, Quit.title, Vector2{Quit.bg.x, Quit.bg.y}, Quit.fontSize, Quit.spacing, WHITE);

    if (showPOPUP)
    {
        // the shade
        DrawRectangle(0, 0, winWidth, winHeight, Color{0, 0, 0, 127});

        DrawRectangleRec(POPUP, blueSea);
        DrawRectangleLinesEx(POPUP, 2, WHITE);

        DrawTextEx(globalFont, gameTitle, {POPUP.x + 20, POPUP.y + 20}, 24, 1.2, YELLOW);
        DrawTextEx(globalFont, "Version 1.0", {POPUP.x + 20, POPUP.y + 60}, 16, 1.0, LIGHTGRAY);
        DrawTextEx(globalFont, "Created by: ...", {POPUP.x + 20, POPUP.y + 85}, 16, 1.0, LIGHTGRAY);

        const char *desc = "A thrilling adventure where you\nsave the universe from boredom.";
        DrawTextEx(globalFont, desc, {POPUP.x + 20, POPUP.y + 115}, 14, 1.0, WHITE);

        DrawTextEx(globalFont, "Click anywhere to close", {POPUP.x + 20, POPUP.y + POPUP.height - 30}, 12, 1.0, WHITE);
    }
}

MainMenu::~MainMenu()
{
    UnloadFont(titleFont);
}