#include "maze.h"
#include <algorithm>
#include <random>
#include <queue>
#include <iostream>
    

void Maze::initializeWalls(int width, int height)
{
    // Initialize walls as pairs between adjacent cells
    // For a grid of width x height, cells are numbered row by row
    // Cell at (row, col) = row * width + col
    
    // Add horizontal walls (between cells in the same row)
    for(int row = 0; row < height; ++row)
    {
        for(int col = 0; col < width - 1; ++col)
        {
            int cell1 = row * width + col;
            int cell2 = row * width + col + 1;
            // Use emplace_back to construct Wall in-place
            walls.emplace_back(cell1, cell2);
        }
    }
    
    // Add vertical walls (between cells in the same column)
    for(int row = 0; row < height - 1; ++row)
    {
        for(int col = 0; col < width; ++col)
        {
            int cell1 = row * width + col;
            int cell2 = (row + 1) * width + col;
            // Use emplace_back to construct Wall in-place
            walls.emplace_back(cell1, cell2);
        }
    }
}

bool Maze::wallRemoval()
{
    if (walls.empty())
    {
        return false;
    }

    while (!walls.empty()) {
        int i = rand() % walls.size();

        int a = walls[i].a;
        int b = walls[i].b;

        int rootA = find(a);
        int rootB = find(b);

        if (rootA != rootB)
        {
            unite(rootA, rootB);
            removedWalls.emplace_back(a, b);
            walls.erase(walls.begin() + i);
            return true;
        }
    }
    return false;
}

//Idea for helper function from Claude
bool Maze::hasWalls() const 
{ 
    return !walls.empty(); 
}

//From Dr. Malloy's website
void Maze::buildAdjList()
{
    int total = root.size();

    adjlist.clear();
    adjlist.resize(total);

    for (const Wall& w : removedWalls)
    {
        int a = w.a;
        int b = w.b;

        adjlist[a].push_back(b);
        adjlist[b].push_back(a);
    }
}


std::vector<int> Maze::findPath(int startCell, int endCell)
{
    buildAdjList();     //only uses removedWalls

    int total = root.size();
    std::vector<bool> visited(total, false);
    std::vector<int> parent(total, -1);
    std::queue<int> q;

    visited[startCell] = true;
    q.push(startCell);

    while (!q.empty())
    {
        int cur = q.front();
        q.pop();

        //If we reached the end cell, reconstruct the path
        if (cur == endCell)
        {
            std::vector<int> path;
            int node = endCell;
            
            //Trace back from end to start using parent pointers
            while (node != -1)
            {
                path.push_back(node);
                node = parent[node];
            }
            
            //Reverse to get path from start to end
            std::reverse(path.begin(), path.end());
            return path;
        }

        //Tracking if node has been visited
        for (int next : adjlist[cur])
        {
            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = cur;  
                q.push(next);
            }
        }
    }

}



void Maze::unite(int i, int j)
{
    int rootI = find(i);
    int rootJ = find(j);

    if(rootI == rootJ)
    {
        return;
    }
    
    // Union: make rootJ point to rootI (or vice versa)
    root[rootJ] = rootI;
}

int Maze::find(int n)
{
    if(root[n] == n)
    {
        return n;
    }

    return(find(root[n]));
}