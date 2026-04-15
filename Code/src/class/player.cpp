#include "variables.hpp"

Player::Player(const char *dirPath, float x, float groundLevel) : Entity(dirPath, Vector2{x, groundLevel}, true)
{
    health = 8;
    velocity = {300.0f, 0}; // Horizontal speed (pixels/sec)

    gravity = 1500.0f;
    jumpForce = 600.0f;
    isOnGround = true;

    damageTimer = 0.0f;

    worldCamera.zoom = 1;
    worldCamera.rotation = 0;
}

void Player::update()
{
    float dt = GetFrameTime();
    if (health <= 0)
        return;

    // 1. DIRECTIONAL INPUT MAPPING
    Direction dir = {0, 0};

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        dir.dx = 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        dir.dx = -1;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        dir.dy = -1; // Negative Y is UP
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        dir.dy = 1; // Positive Y is DOWN

    // 2. HORIZONTAL MOVEMENT
    if (dir.dx != 0)
    {
        coreBox.x += (velocity.x * dir.dx) * dt;

        // Flip the animation frame based on dx
        // Raylib flips the texture if the source rectangle width is negative
        currentAnimation->currentFrame.width = fabsf(currentAnimation->currentFrame.width) * (float)dir.dx;
    }

    // 3. VERTICAL MOVEMENT & JUMPING
    if (IsKeyPressed(KEY_SPACE) && isOnGround)
    {
        velocity.y = -jumpForce;
        isOnGround = false;
    }

    // Apply Gravity
    velocity.y += gravity * dt;
    coreBox.y += velocity.y * dt;

    // 4. GROUND COLLISION (Using groundLevel from variables.hpp)
    if (coreBox.y + coreBox.height >= groundLevel)
    {
        coreBox.y = groundLevel - coreBox.height;
        velocity.y = 0;
        isOnGround = true;
    }

    // 5. STATE MACHINE FOR ANIMATIONS
    if (!isOnGround)
    {
        physicalState = JUMPING;
    }
    else if (dir.dx != 0)
    {
        physicalState = RUNNING;
    }
    else
    {
        physicalState = IDLE;
    }

    // 6. SYNC WITH ENTITY BASE CLASS
    // This updates the internal currentAnimation pointers and frame timers
    Entity::update(true);

    // Window Boundaries
    if (coreBox.x < 0)
        coreBox.x = 0;
    if (coreBox.x + coreBox.width > winWidth)
        coreBox.x = winWidth - coreBox.width;

    // upate the camera
    worldCamera.target = {coreBox.x, coreBox.y};
    worldCamera.offset = {coreBox.width / 2, coreBox.height / 2};
}

void Player::draw()
{
    // Uses the specialized draw for players defined in entity.cpp
    Entity::draw(true);
}

Camera2D *Player::getCamera()
{
    return &worldCamera;
}