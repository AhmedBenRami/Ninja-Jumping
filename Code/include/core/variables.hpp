#ifndef GLOBAL_VARIABLES
#define GLOBAL_VARIABLES

#include <vector>
#include "entity.hpp"
#include "background.hpp"
#include "environment.hpp"
#include "player.hpp"
#include "mainMenu.hpp"
#include "mainMenu.hpp"
#include <thread>
#include <unistd.h>

using namespace std;

// --window
inline unsigned int winWidth = 600;
inline unsigned int winHeight = 600;
inline const char *winTitle = "TITLE";

// Game state to direct the flow of the code
typedef enum
{
    INIT,
    MAIN_MENU,
    NO_INTERACTION,
    LOADING,
    PLAYING,
    PAUSED,
    GAMEOVER,
    WIN,
    EXIT
    // there is a room for NEXT_LEVEL here
} GameState;

inline GameState gState = INIT;

// main background that will be used in the whole game
inline Background *MainBackground = nullptr;
inline MainMenu *Menu = nullptr;

// main font, insteal of the default one, should be called in every drawText function
inline Font globalFont;

// gamesObjects
inline thread *loader = nullptr;
inline bool finishedLoading = false;

// the ground + trees +
inline Environment *Map;

// the main player
inline Player *Peasant;

// inline vector<Entity *> loadObjsList;
// inline vector<GameObject *> drawObjsList;

// thread components
// inline thread loader(loadObjects); // loader where the loading will happen

#endif