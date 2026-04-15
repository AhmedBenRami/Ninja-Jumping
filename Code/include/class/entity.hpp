#ifndef GAME_OBJECT_CLASS_HPP
#define GAME_OBJECT_CLASS_HPP

#include "raylib.h"
#include <iostream>

typedef enum
{
    IDLE,
    RUNNING,
    JUMPING
} EntityState;

typedef struct
{
    Texture2D *tileTexture;
    Rectangle currentFrame;

    int firstIndex, currentIndex, lastIndex;

    float speed;
    float timeLeft;
} Animation;

class Entity
{
protected:
    Rectangle coreBox; // main rectangle to frame the object

    bool isPlayer;
    /*
    direction of the entity
    x=-1 -> going left
    y=-1 -> going down
    x=1 -> going right
    y=1 -> going up
    */

    Image rawImage;
    bool textureHasLoaded;
    Texture2D mainTexture;

    // in case of player
    EntityState physicalState;
    Image idle, running, jumping;
    Texture2D idleTexture, runningTexture, jumpingTexture;
    Animation idleAnimation, runningAnimation, jumpingAnimation;
    Animation *currentAnimation; // indicator for the animation to be happening each frame

public:
    Entity(const char *imagePath, Vector2 position);
    Entity(const char *dirPath, Vector2 position, bool isPlayer);

    virtual void update();
    virtual void update(bool isPlayer);

    virtual void draw();
    virtual void draw(bool isPlayer);

    virtual ~Entity();
};

#endif