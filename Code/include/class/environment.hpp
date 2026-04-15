#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

#include "raylib.h"

typedef struct
{
    Vector2 position;
    Image image;
    Texture2D texture;
} Tree;

typedef struct
{
    Rectangle wallBox;
    Texture2D texture;
} Platform;

typedef struct
{
    Image image;
    Texture2D texture;
    Vector2 position;
} Ground;

class Environment
{
private:
    Ground ground;

    vector<Tree> trees;

    // the wall obstacles
    vector<Platform> platforms;

    bool texturesHasLoaded;

public:
    Environment(const char *dirPath, Vector2 position, char **treeNames, int treeNumbs, int treeNumbsInMap);
    void update();
    void draw();

    float getGroundLevel();
};

#endif