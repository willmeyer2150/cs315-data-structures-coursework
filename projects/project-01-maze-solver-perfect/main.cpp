#include "Maze.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
    std::vector<std::vector<int>> readMaze(const std::string& filename)
    {
        std::ifstream input(filename);
        if (!input) {
            throw std::runtime_error("Could not open '" + filename + "'.");
        }

        std::vector<std::vector<int>> grid;
        std::string line;
        while (std::getline(input, line)) {
            if (line.empty()) {
                throw std::invalid_argument("Maze rows cannot be empty.");
            }

            std::vector<int> row;
            for (char character : line) {
                if (character != '0' && character != '1') {
                    throw std::invalid_argument("Maze rows may contain only 0s and 1s.");
                }
                row.push_back(character - '0');
            }
            grid.push_back(std::move(row));
        }
        return grid;
    }

    void printGrid(const std::vector<std::vector<int>>& grid)
    {
        for (const auto& row : grid) {
            for (int cell : row) {
                std::cout << cell;
            }
            std::cout << '\n';
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input-file>\n";
        return 1;
    }

    try {
        auto grid = readMaze(argv[1]);
        printGrid(grid);
        std::cout << '\n';

        Maze maze(std::move(grid));
        std::cout << "There are " << maze.rows() << " rows in this grid.\n"
                  << "There are " << maze.cols() << " columns in this grid.\n\n";
        maze.findPath();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
