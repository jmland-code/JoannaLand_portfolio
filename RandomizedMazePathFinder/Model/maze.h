#ifndef MAZE_H
#define MAZE_H
#include <vector>

struct Wall {
    int a;
    int b;

    Wall(int a, int b) : a(a), b(b) {}
};

class Maze
{
    private:
        int startCell;
        int endCell;
        std::vector<int> root;
        std::vector<Wall> walls;
        std::vector<Wall> removedWalls;
        std::vector<std::vector<int>> adjlist;
    public:
        Maze(int n) : root(n)
        {
            for(int i = 0; i < n; ++i)
            {
                root[i] = i;
            }
            // Set start to upper left (cell 0) and end to bottom right (last cell)
            startCell = 0;
            endCell = n - 1;
        }
        void initializeWalls(int width, int height);
        bool wallRemoval();
        bool hasWalls() const;
        std::vector<int> findPath(int startCell, int endCell);
        void buildAdjList();
        void unite(int i, int j);
        int find(int n);
        int getStartCell() const { return startCell; }
        int getEndCell() const { return endCell; }
        const std::vector<Wall>& getWalls() const { return walls; }
};

#endif