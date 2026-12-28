#ifndef MAP_H
#define MAP_H

#include <cmath>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Cell.h"
#include "Queue.h"

class Map {
private:
    int dimension = 0;

    Cell* topLeftCell = nullptr;
    Cell* startCell = nullptr;


    std::vector<std::unique_ptr<Cell>> cells;

    void print(bool pathOnly) {
        for (Cell* row = topLeftCell;
             row != nullptr;
             row = row->getSouth()) {

            for (Cell* cell = row;
                 cell != nullptr;
                 cell = cell->getEast()) {

                if (pathOnly)
                    std::cout << (cell->isOnPath() ? 'O' : 'X');
                else
                    std::cout << cell->getLetter();

                if (cell->getEast() != nullptr)
                    std::cout << ' ';
            }

            std::cout << '\n';
        }
    }

public:
    explicit Map(std::string pathToMapFile) {
        std::ifstream input(pathToMapFile);

        if (!input)
            throw std::string("Cannot open map file: ") + pathToMapFile;

        Queue<char> letters;

        char letter;
        int startCount = 0;
        int endCount = 0;

        // Read every letter before calculating the map dimension.
        while (input >> letter) {
            if (letter != 'F' && letter != 'B' &&
                letter != 'S' && letter != 'E') {

                throw std::string("Invalid map character: ") + letter;
            }

            letters.enqueue(letter);

            if (letter == 'S')
                ++startCount;

            if (letter == 'E')
                ++endCount;
        }

        if (input.bad())
            throw std::string("Error reading map file");

        int numberOfCells = letters.size();

        dimension = static_cast<int>(std::sqrt(numberOfCells));

        if (numberOfCells == 0 ||
            dimension * dimension != numberOfCells) {

            throw std::string("Map must be nonempty and square");
        }

        if (startCount != 1 || endCount != 1) {
            throw std::string(
                "Map must contain exactly one START and one END"
            );
        }

        cells.reserve(numberOfCells);

        // Create each Cell on the heap.
        for (int index = 0; index < numberOfCells; ++index) {
            int row = index / dimension;
            int col = index % dimension;

            cells.push_back(
                std::make_unique<Cell>(row, col, letters.dequeue())
            );

            if (cells.back()->getType() == START)
                startCell = cells.back().get();
        }

        topLeftCell = cells.front().get();

        // Connect neighboring cells.
        for (int row = 0; row < dimension; ++row) {
            for (int col = 0; col < dimension; ++col) {
                int index = row * dimension + col;
                Cell* cell = cells[index].get();

                if (row > 0) {
                    cell->setNeighbor(
                        NORTH, cells[index - dimension].get()
                    );
                }

                if (col < dimension - 1) {
                    cell->setNeighbor(
                        EAST, cells[index + 1].get()
                    );
                }

                if (row < dimension - 1) {
                    cell->setNeighbor(
                        SOUTH, cells[index + dimension].get()
                    );
                }

                if (col > 0) {
                    cell->setNeighbor(
                        WEST, cells[index - 1].get()
                    );
                }
            }
        }
    }

    ~Map() = default;

    Map(const Map&) = delete;
    Map& operator=(const Map&) = delete;

    Cell* getStartCell() {
        return startCell;
    }

    void printMap() {
        print(false);
    }

    void printPathThroughMap() {
        print(true);
    }
};

#endif