#ifndef BACKGROUND_HPP
#define BACKGROUND_HPP

#include <vector>
#include <iostream>
using namespace std;

typedef struct
{
    Texture2D image;
    Vector2 position;
    float scale;
} Img;

class Background
{

private:
    Img back, front[2]; // the sky and mountains

    // loading icon
    Rectangle loadingIco;
    float rotation;

    // mountain animation
    Vector2 lastCoordinates;

    int timer; // to give a loading ilusion

public:
    Background(const char *bgPath, char *fgPath);

    void update();
    void draw();
};

#endif