#include "variables.hpp"
#include <iostream>
using namespace std;

// constructor for normal non controlled entities
Entity::Entity(const char *imagePath, Vector2 position)
{
    isPlayer = false;
    rawImage = LoadImage(imagePath);
    if (!IsImageValid(rawImage))
    {
        cout << "error while loading the image" << endl;
        exit(3);
    }
    textureHasLoaded = false;

    coreBox.width = rawImage.width;
    coreBox.height = rawImage.height;
    coreBox.x = position.x;
    coreBox.y = position.y - coreBox.height;
}

// constructor for the player
Entity::Entity(const char *dirPath, Vector2 position, bool isPlayer)
{
    this->isPlayer = isPlayer;
    idle = LoadImage(TextFormat("%s/Idle.png", dirPath));
    running = LoadImage(TextFormat("%s/Run.png", dirPath));
    jumping = LoadImage(TextFormat("%s/Jump.png", dirPath));

    if (!IsImageValid(idle) || !IsImageValid(running) || !IsImageValid(jumping))
    {
        cout << "error while loading the sprites" << endl;
        exit(4);
    }

    textureHasLoaded = false;

    coreBox.width = idle.height;
    coreBox.height = idle.height;
    coreBox.x = position.x;
    coreBox.y = position.y - coreBox.height;

    physicalState = IDLE;

    // animation setup
    idleAnimation = {
        .tileTexture = &idleTexture,
        .currentFrame = coreBox,
        .firstIndex = 0,
        .currentIndex = 0,
        // .lastIndex = idleTexture.width / idleTexture.height,

        .speed = 0.15,
        .timeLeft = 0.15,
    };

    runningAnimation = {
        .tileTexture = &runningTexture,
        .currentFrame = coreBox,
        .firstIndex = 0,
        .currentIndex = 0,
        // .lastIndex = runningTexture.width / runningTexture.height,

        .speed = 0.15,
        .timeLeft = 0.15,
    };

    jumpingAnimation = {
        .tileTexture = &jumpingTexture,
        .currentFrame = coreBox,
        .firstIndex = 0,
        .currentIndex = 0,
        // .lastIndex = jumpingTexture.width / jumpingTexture.height,

        .speed = 0.15,
        .timeLeft = 0.15,
    };

    currentAnimation = &idleAnimation;
}

// update for normal entities
void Entity::update()
{
    // to ensure the texture loading happens in the main thread
    if (!textureHasLoaded)
    {
        mainTexture = LoadTextureFromImage(rawImage);
        if (!IsTextureValid(mainTexture))
        {
            cout << "The image Texture is not valid" << endl;
            exit(5);
        }
        textureHasLoaded = true;
    }
}

// update for controlled entity
void Entity::update(bool isPlayer)
{
    // to ensure the texture loading happens in the main thread
    if (!textureHasLoaded)
    {
        idleTexture = LoadTextureFromImage(idle);
        runningTexture = LoadTextureFromImage(running);
        jumpingTexture = LoadTextureFromImage(jumping);

        if (!IsTextureValid(idleTexture) || !IsTextureValid(runningTexture) || !IsTextureValid(jumpingTexture))
        {
            cout << "The image textures of the player are not valid" << endl;
            exit(6);
        }
        idleAnimation.lastIndex = idleTexture.width / idleTexture.height,
        runningAnimation.lastIndex = runningTexture.width / runningTexture.height,
        jumpingAnimation.lastIndex = jumpingTexture.width / jumpingTexture.height,
        textureHasLoaded = true;
    }

    // changing the animation based on the physical state
    switch (physicalState)
    {
    case IDLE:
        currentAnimation = &idleAnimation;
        break;

    case RUNNING:
        currentAnimation = &runningAnimation;
        break;

    case JUMPING:
        currentAnimation = &jumpingAnimation;
        break;

    default:
        break;
    }

    // 3. Update the current animation
    currentAnimation->timeLeft -= GetFrameTime();

    if (currentAnimation->timeLeft <= 0)
    {

        // Add 1 to the frame index, or reset it to 0 if it reached the end
        currentAnimation->currentIndex = (currentAnimation->currentIndex >= currentAnimation->lastIndex) ? 0 : currentAnimation->currentIndex + 1;

        // Update the source rectangle
        currentAnimation->currentFrame.x = (float)currentAnimation->currentIndex * currentAnimation->tileTexture->height;

        // Reset the timer for the next frame
        currentAnimation->timeLeft = currentAnimation->speed;
    }
}

void Entity::draw()
{
    DrawTexture(mainTexture, coreBox.x, coreBox.y, WHITE);
}

void Entity::draw(bool isPlayer)
{
    DrawTexturePro(*(currentAnimation->tileTexture), currentAnimation->currentFrame, coreBox, {0, 0}, 0, WHITE);
}

Entity::~Entity()
{
    if (isPlayer)
    {
        UnloadImage(idle);
        UnloadImage(running);
        UnloadImage(jumping);
        UnloadTexture(idleTexture);
        UnloadTexture(runningTexture);
        UnloadTexture(jumpingTexture);
    }
    else
    {
        UnloadImage(rawImage);
        UnloadTexture(mainTexture);
    }
}