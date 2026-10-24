#include "Maze.h"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
    constexpr int OPEN = 0;
    constexpr int WALL = 1;
    constexpr int ROUTE = 2;
    constexpr int EXPLORED = 3;
}

Maze::Maze(std::vector<std::vector<int>> grid) : grid_(std::move(grid))
{
    if (grid_.empty() || grid_[0].empty()) {
        throw std::invalid_argument("The maze cannot be empty.");
    }

    const size_t width = grid_[0].size();
    for (const auto& row : grid_) {
        if (row.size() != width) {
            throw std::invalid_argument("The maze must be rectangular.");
        }
        for (int cell : row) {
            if (cell != OPEN && cell != WALL) {
                throw std::invalid_argument("The maze may contain only 0s and 1s.");
            }
        }
    }
}

size_t Maze::rows() const { return grid_.size(); }
size_t Maze::cols() const { return grid_[0].size(); }

void Maze::findPath()
{
    if (!findStartGoal()) {
        printSolution();
        return;
    }

    path_.push(start_);
    grid_[start_.first][start_.second] = ROUTE;

    while (!path_.empty() && path_.top() != goal_) {
        const Position current = path_.top();

        // Follow the first available neighbor. With none available, remove
        // this dead end and return to the previous cell.
        if (!findUnexploredNeighbor(current)) {
            grid_[current.first][current.second] = EXPLORED;
            path_.pop();
        }
    }

    std::cout << (path_.empty() ? "No path found.\n" : "Path found!\n")
              << '\n';
    printSolution();
}

bool Maze::findStartGoal()
{
    std::vector<Position> openings;

    // Scan the boundary once so a corner cannot be counted twice.
    for (int row = 0; row < static_cast<int>(rows()); ++row) {
        for (int col = 0; col < static_cast<int>(cols()); ++col) {
            const bool onBoundary = row == 0 || col == 0 ||
                                    row == static_cast<int>(rows()) - 1 ||
                                    col == static_cast<int>(cols()) - 1;
            if (onBoundary && grid_[row][col] == OPEN) {
                openings.emplace_back(row, col);
            }
        }
    }

    if (openings.size() != 2) {
        std::cerr << "Expected 2 openings, but found " << openings.size()
                  << "; this maze is not solvable.\n";
        return false;
    }

    start_ = openings[0];
    goal_ = openings[1];
    std::cout << "Openings found: 2\n"
              << "(" << start_.first << ", " << start_.second << ")\n"
              << "(" << goal_.first << ", " << goal_.second << ")\n";
    return true;
}

bool Maze::findUnexploredNeighbor(Position current)
{
    const auto [row, col] = current;

    // Search order: down, right, up, left.
    constexpr std::array<Position, 4> directions{{
        {1, 0}, {0, 1}, {-1, 0}, {0, -1}
    }};

    for (const auto [rowOffset, colOffset] : directions) {
        if (pushNeighbor({row + rowOffset, col + colOffset})) {
            return true;
        }
    }
    return false;
}

bool Maze::pushNeighbor(Position neighbor)
{
    if (!inBounds(neighbor) || grid_[neighbor.first][neighbor.second] != OPEN) {
        return false;
    }

    // Mark when pushed so a cell cannot be added to the stack more than once.
    grid_[neighbor.first][neighbor.second] = ROUTE;
    path_.push(neighbor);
    return true;
}

bool Maze::inBounds(Position position) const
{
    return position.first >= 0 && position.first < static_cast<int>(rows()) &&
           position.second >= 0 && position.second < static_cast<int>(cols());
}

void Maze::printSolution() const
{
    for (const auto& row : grid_) {
        for (int cell : row) {
            if (cell == ROUTE) {
                std::cout << "\033[31m*\033[0m"; // Red asterisk for the route.
            } else {
                std::cout << cell;
            }
        }
        std::cout << '\n';
    }
}
