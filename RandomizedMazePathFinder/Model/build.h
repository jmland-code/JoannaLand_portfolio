#ifndef BUILD_H
#define BUILD_H
#include "maze.h"
#include <iostream>
#include <vector>
#include <SDL2/SDL.h>

// Forward declaration
struct SDL_Renderer;

const int CELL_SIZE = 40;
const int BORDER = 100;
const int CELL_PADDING = 2;
const int CELL_INNER = CELL_SIZE - 2 * CELL_PADDING;

class BuildGraph
{
    private:
    
    public:
        void sdl_line(SDL_Renderer* renderer, int, int, int, int);
        void drawBorder(SDL_Renderer* renderer, int, int);
        void drawInnerWalls(SDL_Renderer* renderer, const std::vector<Wall>& walls, int cols);
        void drawPath(SDL_Renderer* renderer, const std::vector<int>& path, int cols);
        void drawCell(SDL_Renderer* renderer, int cell, int cols, SDL_Color color);
};

#endif 