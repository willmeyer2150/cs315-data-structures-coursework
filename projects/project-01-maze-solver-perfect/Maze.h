#ifndef MAZE_H
#define MAZE_H

#include <cstddef>
#include <stack>
#include <utility>
#include <vector>

class Maze {
public:
    using Position = std::pair<int, int>; // {row, column}

    explicit Maze(std::vector<std::vector<int>> grid);
    size_t rows() const;
    size_t cols() const;

    // Search from one boundary opening to the other using iterative DFS.
    void findPath();

private:
    std::vector<std::vector<int>> grid_;
    std::stack<Position> path_;
    Position start_{};
    Position goal_{};

    bool findStartGoal();
    bool findUnexploredNeighbor(Position current);
    bool pushNeighbor(Position neighbor);
    bool inBounds(Position position) const;
    void printSolution() const;
};

#endif // MAZE_H
