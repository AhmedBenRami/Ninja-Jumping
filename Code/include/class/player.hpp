#include "entity.hpp"
#include "raymath.h"

typedef struct
{
    char dx;
    char dy;
} Direction;

class Player : public Entity
{
private:
    Camera2D worldCamera;
    int health;

    // physics of the player
    Vector2 velocity;
    float gravity, jumpForce;
    bool isOnGround;
    float groundLevel = 450.0f; // Example value, adjust to your scene

    Direction directions; // dx and dy

    float damageTimer; // timer to ensure the player's health decrease each damageTimer moment, not each frame

public:
    Player(const char *dirPath, float x, float groundLevel);
    void update() override;
    void draw() override;
    Camera2D *getCamera();
};
