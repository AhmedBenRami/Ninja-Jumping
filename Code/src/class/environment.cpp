
#include "variables.hpp"

Environment::Environment(const char *dirPath, Vector2 position, char **treeNames, int treeNumbs, int treeNumbsInMap)
{
    ground.position = position;
    ground.image = LoadImage(TextFormat("%s/ground.png", dirPath));

    for (int i = 0; i < treeNumbsInMap; i++)
    {
        Tree newTree;
        newTree.position = {(float)GetRandomValue(0, ground.image.width), (float)ground.image.height};

        char treeName[100];
        TextCopy(treeName, treeNames[GetRandomValue(0, treeNumbs - 1)]);
        TextCopy(treeName, TextFormat("%s/%s", dirPath, treeName));
        newTree.image = LoadImage(treeName);
        trees.push_back(newTree);
    }

    texturesHasLoaded = false;
}

void Environment::update()
{
    if (!texturesHasLoaded)
    {
        ground.texture = LoadTextureFromImage(ground.image);

        for (Tree tree : trees)
        {
            tree.texture = LoadTextureFromImage(tree.image);
        }

        texturesHasLoaded = true;
    }
}

void Environment::draw()
{
    DrawTextureV(ground.texture, ground.position, WHITE);
    for (Tree tree : trees)
    {
        DrawTextureV(tree.texture, tree.position, WHITE);
    }
}

float Environment::getGroundLevel()
{
    return ground.position.y;
}