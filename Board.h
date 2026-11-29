#pragma once
#include <vector>
#include <memory>
#include "Types.h"
#include "Ship.h"

class Board
{
public:
    static constexpr int SIZE = 10;

private:
    CellState grid[SIZE][SIZE];
    Ship* shipGrid[SIZE][SIZE];
    std::vector<std::unique_ptr<Ship>> fleet; // kontener będący właścicielem wszystkich statków na tej planszy

    bool isInside(Coord c) const;
    bool canPlace(int size, Coord start, bool horizontal) const;

public:
    Board();

    bool placeShip(std::unique_ptr<Ship> ship, Coord start, bool horizontal);
    ShotResult receiveShot(Coord target);
    bool allSunk() const;
    void print(bool hideShips) const;
};