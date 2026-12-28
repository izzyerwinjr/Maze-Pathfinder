#ifndef CELL_H
#define CELL_H

#include <string>

enum CellType {
    FREE,
    BLOCKED,
    START,
    END
};

enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

class Cell {
private:
    int row;
    int col;
    CellType type;

    bool traversed = false;
    bool onPath = false;

    Cell* neighbors[4] = {
        nullptr, nullptr, nullptr, nullptr
    };

public:
    Cell(int row, int col, char letter)
        : row(row), col(col) {

        switch (letter) {
            case 'F': type = FREE; break;
            case 'B': type = BLOCKED; break;
            case 'S': type = START; break;
            case 'E': type = END; break;

            default:
                throw std::string("Invalid cell type");
        }
    }

    int getRow() const {
        return row;
    }

    int getCol() const {
        return col;
    }

    CellType getType() const {
        return type;
    }

    char getLetter() const {
        switch (type) {
            case FREE: return 'F';
            case BLOCKED: return 'B';
            case START: return 'S';
            case END: return 'E';
        }

        return '?';
    }

    bool wasTraversed() const {
        return traversed;
    }

    bool isOnPath() const {
        return onPath;
    }

    void setTraversed(bool value) {
        traversed = value;
    }

    void setOnPath(bool value) {
        onPath = value;
    }

    void setNeighbor(Direction direction, Cell* cell) {
        neighbors[direction] = cell;
    }

    Cell* getNeighbor(Direction direction) const {
        return neighbors[direction];
    }

    Cell* getNorth() const {
        return neighbors[NORTH];
    }

    Cell* getEast() const {
        return neighbors[EAST];
    }

    Cell* getSouth() const {
        return neighbors[SOUTH];
    }

    Cell* getWest() const {
        return neighbors[WEST];
    }
};

#endif