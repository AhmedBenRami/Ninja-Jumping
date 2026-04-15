// #include "../../include/core/mainFunctions.hpp"
// #include "../../include/core/variables.hpp"
#include "mainFunctions.hpp"
#include "variables.hpp"
#include "raylib.h"

void initialize()
{
    // init graphic window
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(winWidth, winHeight, winTitle);
    if (!IsWindowReady())
    {
        cout << "Error while loading the window" << endl;
        exit(1);
    }
    SetTargetFPS(30);

    // init audio device
    InitAudioDevice();
    if (!IsAudioDeviceReady())
    {
        cout << "Error while loading the audio device" << endl;
        exit(2);
    }

    // define the main font
    globalFont = LoadFont("Fonts/Early GameBoy.ttf");
    if (!IsFontValid(globalFont))
    {
        cout << "Could not load the global font" << endl;
        exit(3);
    }
    MainBackground = new Background("Texture/Background/sky.png", "Texture/Background/mountain.png");
}

void checkWindowResizing()
{
    // check if the window scale changes
    if (IsWindowResized())
    {
        winWidth = GetScreenWidth();
        winHeight = GetScreenHeight();
    }

    // checking the close buttons
    if (WindowShouldClose())
    {
        gState = EXIT;
    }
}

void update()
{
    checkWindowResizing();
    MainBackground->update();

    switch (gState)
    {
    case MAIN_MENU:
        if (Menu == nullptr)
        {
            Menu = new MainMenu("NOTHING", "Fonts/8-bit Arcade In.ttf");
        }
        Menu->update();
        break;

    case LOADING:
        if (loader == nullptr)
        {
            loader = new thread(loadRessources);
            loader->detach();
        }

        if (finishedLoading)
        {
            delete loader;
            loader = nullptr;
            gState = PLAYING;
        }

        break;

    case PLAYING:
        Map->update();
        Peasant->update();
        // for (Entity *element : loadObjsList)
        // {
        //     element->update();
        // }
        break;

    default:
        break;
    }
}

void draw()
{
    BeginDrawing();
    ClearBackground(BLACK);
    MainBackground->draw();

    switch (gState)
    {
    case MAIN_MENU:
        Menu->draw();
        break;

    case PLAYING:
        BeginMode2D(*(Peasant->getCamera()));
        Map->draw();
        Peasant->draw();

        // for (Entity *element : loadObjsList)
        // {
        //     element->draw();
        // }
        EndMode2D();
        break;
    default:
        break;
    }
    EndDrawing();
}

void close()
{
    CloseAudioDevice();
    CloseWindow();
    // drawingObjects.clear(); // to remove all elements in the drawing list
}

void loadRessources()
{
    // load map
    char *treeNames[] = {"longTree.png", "wideTree.png", "averageTree.png"};
    Map = new Environment("./Texture//Environment", {0, 800}, treeNames, 3, 5);

    // load player
    Peasant = new Player("./Texture/Player", 10, Map->getGroundLevel());
    // cout << "here : " << Map->getGroundLevel() << endl;
    sleep(3);
    finishedLoading = true;
}
