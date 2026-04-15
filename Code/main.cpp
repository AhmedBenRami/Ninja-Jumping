#include "variables.hpp"
#include "mainFunctions.hpp"

int main()
{
    initialize();

    while (gState != EXIT)
    {
        update();
        draw();
    }
    close();
}