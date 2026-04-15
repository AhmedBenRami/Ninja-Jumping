#ifndef MAIN_FUNCTIONS_HPP
#define MAIN_FUNCTIONS_HPP
// #pragma once

#include "raylib.h"

// #include "variables.hpp"
#include <iostream>
#include <thread>
#include <atomic>

void checkWindowResizing();

void initialize();
void update();
void draw();
void close();

void loadRessources();

#endif