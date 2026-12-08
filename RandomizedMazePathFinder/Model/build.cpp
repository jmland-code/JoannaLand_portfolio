#include "build.h"

//Drawing the entire line (used when drawing the border)
void BuildGraph::sdl_line(SDL_Renderer* renderer, int x1, int y1, int x2, int y2) {
  SDL_SetRenderDrawColor(renderer, 255, 105, 180, 255);
  SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
}

//Creating the border of the maze that already has an entrance and exit
void BuildGraph::drawBorder(SDL_Renderer* renderer, int width, int height)
{
    int left   = BORDER;
    int right  = BORDER + width * CELL_SIZE;
    int top    = BORDER;
    int bottom = BORDER + height * CELL_SIZE;

    //Top boarder
    sdl_line(renderer, left, top, right, top);

    // Skip the first vertical segment
    int leftGapEnd   = top + CELL_SIZE;

    //Left boarder that has the entrance
    sdl_line(renderer, left, leftGapEnd, left, bottom);

    // The exit is the bottom cell on the right
    int rightGapStart = bottom - CELL_SIZE;

    //Right boarder that has the exit
    sdl_line(renderer, right, top, right, rightGapStart);

    //Bottom boarder
    sdl_line(renderer, left, bottom, right, bottom);
}

//From Dr.Malloy!
// Here is where I draw inner walls that I generated in makeInnerWalls
//Adjustments made -> changed to a vector and used the dot operator in
//order to store the coordinates of my animated walls to my vector Wall
void BuildGraph::drawInnerWalls(SDL_Renderer* renderer, const std::vector<Wall>& walls, int cols) {
  for (const Wall& w : walls) {
    int a = w.a;
    int b = w.b;

    // Convert cell numbers to (row, col)
    int rowA = a / cols;
    int colA = a % cols;
    int rowB = b / cols;
    int colB = b % cols;

    // Top-left pixel of cell A
    int xA = BORDER + colA * CELL_SIZE;
    int yA = BORDER + rowA * CELL_SIZE;

    // Vertical wall (b == a + 1)
    if (rowA == rowB && colB == colA + 1) {
      int x = xA + CELL_SIZE;
      int y1 = yA;
      int y2 = yA + CELL_SIZE;
      SDL_RenderDrawLine(renderer, x, y1, x, y2);
    }
    // Horizontal wall (b == a + cols)
    else if (colA == colB && rowB == rowA + 1) {
      int y = yA + CELL_SIZE;
      int x1 = xA;
      int x2 = xA + CELL_SIZE;
      SDL_RenderDrawLine(renderer, x1, y, x2, y);
    }
  }
}

//Helper function for drawPath
void BuildGraph::drawCell(SDL_Renderer* renderer, int cell, int cols, SDL_Color color)
{
    int row = cell / cols;
    int col = cell % cols;

    int x = BORDER + col * CELL_SIZE + CELL_PADDING;
    int y = BORDER + row * CELL_SIZE + CELL_PADDING;

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, CELL_INNER, CELL_INNER};
    SDL_RenderFillRect(renderer, &rect);
}

//Responsible for drawing the path from the start to the end
void BuildGraph::drawPath(SDL_Renderer* renderer, const std::vector<int>& path, int cols)
{
  if(path.empty())
  {
    return;
  }

  //Start color is light green
  SDL_Color startColor = {144, 238, 144, 255};
  //End color is light red
  SDL_Color endColor   = {255, 182, 193, 255};
  //Path color is hot pink
  SDL_Color pathColor  = {255, 105, 180, 255};

  //Draw the path (skip first and last)
  for(int i = 1; i < (int)path.size() - 1; ++i)
  {
    drawCell(renderer, path[i], cols, pathColor);
  }

  //Draw the start (do this after path so it's on top)
  drawCell(renderer, path.front(), cols, startColor);
  
  //Draw the end (do this after path so it's on top)
  drawCell(renderer, path.back(), cols, endColor);
}