#ifndef TRACKER_H
#define TRACKER_H

#include <iostream>
#include <string>

#include "Cell.h"
#include "Stack.h"

class Tracker {
private:
    Cell* current;
    Stack<Cell*> history;

    bool attempted = false;
    bool found = false;

    void printCell(const Cell* cell) {
        std::cout << "row: " << cell->getRow()
                  << " col: " << cell->getCol()
                  << " Type: " << cell->getLetter();
    }

public:
    explicit Tracker(Cell* startCell)
        : current(startCell) {}

    bool findPath() {
        if (attempted)
            return found;

        attempted = true;

        if (current == nullptr)
            throw std::string("Tracker has no starting cell");

        const char* directionNames[] = {
            "North", "East", "South", "West"
        };

        current->setTraversed(true);
        current->setOnPath(true);
        history.push(current);

        std::cout << "Starting at: ";
        printCell(current);
        std::cout << '\n';

        while (!history.isEmpty()) {
            current = history.top();

            if (current->getType() == END) {
                found = true;
                std::cout << "Destination reached!\n";
                return true;
            }

            bool moved = false;

            for (int direction = NORTH;
                 direction <= WEST;
                 ++direction) {

                Cell* next = current->getNeighbor(
                    static_cast<Direction>(direction)
                );

                if (next == nullptr ||
                    next->getType() == BLOCKED ||
                    next->wasTraversed()) {

                    continue;
                }

                next->setTraversed(true);
                next->setOnPath(true);

                history.push(next);
                current = next;

                std::cout << "Going "
                          << directionNames[direction] << ' ';

                printCell(current);
                std::cout << '\n';

                moved = true;
                break;
            }

            if (!moved) {
                Cell* deadEnd = history.pop();

                // Remove this dead end from the final path.
                deadEnd->setOnPath(false);

                if (!history.isEmpty()) {
                    current = history.top();

                    std::cout << "Backtracking from: ";
                    printCell(deadEnd);

                    std::cout << " to: ";
                    printCell(current);
                    std::cout << '\n';
                } else {
                    current = nullptr;
                }
            }
        }

        std::cout << "No path exists from START to END.\n";
        return false;
    }
};

#endif