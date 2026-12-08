#include "sdl.h"
#include "../Model/build.h"
#include "../Model/maze.h"

void sdl(int width, int height, Maze& maze)
{
    int startCell = maze.getStartCell();
    int endCell = maze.getEndCell();

    //Line drawing program     Brian Malloy    Oct 30, 2025 (Lines 13-60)
    SDL_Init(SDL_INIT_EVERYTHING);

    SDL_Window* window = SDL_CreateWindow("SDL2 Line Drawing", 
    SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

    BuildGraph graph;

    maze.initializeWalls(width, height); 
    
    //Generate the perfect maze without animation
    int totalCells = width * height;
    int maxEdges = totalCells - 1;
    int edgesAdded = 0;
    
    while(edgesAdded < maxEdges && maze.hasWalls())
    {
        if (maze.wallRemoval())
        {
            edgesAdded++;
        }
    }
    
    //Clear the screen to white
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); 
    SDL_RenderClear(renderer); 

    //Draw the completed maze
    graph.drawBorder(renderer, width, height);
    graph.drawInnerWalls(renderer, maze.getWalls(), width);

    //Present the rendered content
    SDL_RenderPresent(renderer);
    
    SDL_Delay(700); 
    
    //Get the path from start to end
    std::vector<int> path = maze.findPath(startCell, endCell);
    
    //Animate the path through the maze
    //Set start to light green and end to light red
    //Set path to light blue
    if(!path.empty())
    {
        //Draw start cell in light green
        SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); 
        SDL_RenderClear(renderer);
        graph.drawBorder(renderer, width, height);
        graph.drawInnerWalls(renderer, maze.getWalls(), width);
        
        //Draw partial path (just start)
        std::vector<int> partialPath;
        partialPath.push_back(path[0]);
        graph.drawPath(renderer, partialPath, width);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(300);
        
        //Animate path cell by cell
        for(size_t i = 1; i < path.size(); ++i)
        {
            //Clear the screen
            SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); 
            SDL_RenderClear(renderer);
            
            //Redraw maze
            graph.drawBorder(renderer, width, height);
            graph.drawInnerWalls(renderer, maze.getWalls(), width);
            
            //Draw path up to current position
            std::vector<int> partialPath(path.begin(), path.begin() + i + 1);
            graph.drawPath(renderer, partialPath, width);
            
            //Update the display and delay
            SDL_RenderPresent(renderer); 
            SDL_Delay(100);
        }
    }

    SDL_Event event;
    bool running = true;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }
    }
        
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return;
}