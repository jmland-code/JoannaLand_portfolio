#include <iostream>
#include "../View/sdl.h"
#include "../Model/maze.h"

int main()
{
    int w;
    int h;

    std::cout << "Please input a width and height" << std::endl;
    std::cin >> w >> h;

    Maze maze(w * h);

    sdl(w, h, maze);
    
    return 0;
}