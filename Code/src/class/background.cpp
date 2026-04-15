#include "variables.hpp"
#include <cmath>

Background::Background(const char *bgPath, char *fgPath)
{
    // Load textures
    front[0].image = LoadTexture(fgPath);
    back.image = LoadTexture(bgPath);

    // Validate textures
    if (front[0].image.id == 0 || back.image.id == 0)
    {
        cout << "The image is not valid" << endl;
        exit(3);
    }

    // Initialize positions
    back.position = {0, 0};
    front[0].position = {0, 0};
    front[1] = front[0];     // copy texture and scale
    front[1].position.x = 0; // will be set correctly in update

    // Precompute aspect ratios (width/height) for scaling
    back.scale = (float)back.image.width / back.image.height;
    front[0].scale = (float)front[0].image.width / front[0].image.height;
    front[1].scale = front[0].scale;

    // Loading icon rectangle (bottom‑right corner)
    loadingIco = Rectangle{(float)winWidth - 30, (float)winHeight - 30, 20, 20};
    rotation = 0;

    timer = 60;
}

void Background::update()
{
    // --- Handle dynamic window resizing ---
    // Compute draw heights = window height, then widths preserving aspect ratio
    float backDrawWidth = back.scale * winHeight;
    float frontDrawWidth = front[0].scale * winHeight;

    // --- Update scrolling front layers (two instances for seamless loop) ---
    front[0].position.x -= 2.0f; // scroll speed, adjust as needed
    front[1].position.x = front[0].position.x + frontDrawWidth;

    // Wrap around when first instance leaves the screen
    if (front[0].position.x + frontDrawWidth <= 0)
    {
        front[0].position.x = front[1].position.x + frontDrawWidth;
        // swap roles to keep the array consistent
        std::swap(front[0], front[1]);
    }

    // --- Loading icon rotation ---
    rotation += 2.0f;
    if (rotation > 360.0f)
        rotation -= 360.0f;

    if (timer == 0)
        gState = MAIN_MENU;

    timer--;
}

void Background::draw()
{
    // ----- Draw fixed background (tiled horizontally) -----
    float backDrawWidth = back.scale * winHeight;
    int tileCount = (int)ceil((float)winWidth / backDrawWidth);
    for (int i = 0; i < tileCount; ++i)
    {
        DrawTexturePro(
            back.image,
            Rectangle{0, 0, (float)back.image.width, (float)back.image.height},
            Rectangle{back.position.x + i * backDrawWidth, back.position.y,
                      backDrawWidth, (float)winHeight},
            Vector2{0, 0},
            0.0f,
            WHITE);
    }

    // ----- Draw moving front (two instances) -----
    float frontDrawWidth = front[0].scale * winHeight;
    for (int i = 0; i < 2; ++i) // only front[0] and front[1] are used
    {
        DrawTexturePro(
            front[i].image,
            Rectangle{0, 0, (float)front[i].image.width, (float)front[i].image.height},
            Rectangle{front[i].position.x, front[i].position.y,
                      frontDrawWidth, (float)winHeight},
            Vector2{0, 0},
            0.0f,
            WHITE);
    }

    // ----- Draw loading icon if in LOADING state -----
    if (gState == LOADING || gState == INIT)
    {
        DrawTextEx(globalFont, "loading", {loadingIco.x - 100, loadingIco.y}, 13, 1.5, WHITE);
        DrawRectanglePro(
            loadingIco,
            Vector2{loadingIco.width / 2, loadingIco.height / 2},
            rotation,
            WHITE);
    }
}