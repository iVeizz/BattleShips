#include "Board.h"
#include <iostream>
#include <utility>

Board::Board()
{
    for (int r = 0; r < SIZE; ++r)
    {
        for (int c = 0; c < SIZE; ++c)
        {
            grid[r][c] = CellState::Empty;
            shipGrid[r][c] = nullptr;
        }
    }
}

bool Board::isInside(Coord c) const
{
    return c.row >= 0 && c.row < SIZE && c.col >= 0 && c.col < SIZE;
}

bool Board::canPlace(int size, Coord start, bool horizontal) const
{
    for (int i = 0; i < size; ++i)
    {
        int r = horizontal ? start.row : start.row + i;
        int c = horizontal ? start.col + i : start.col;

        if (!isInside({r, c}) || grid[r][c] != CellState::Empty)
        {
            return false;
        }
    }
    return true;
}

bool Board::placeShip(std::unique_ptr<Ship> ship, Coord start, bool horizontal)
{
    if (!ship || !canPlace(ship->getSize(), start, horizontal))
    {
        return false;
    }

    for (int i = 0; i < ship->getSize(); ++i)
    {
        int r = horizontal ? start.row : start.row + i;
        int c = horizontal ? start.col + i : start.col;

        grid[r][c] = CellState::Ship;
        shipGrid[r][c] = ship.get();
    }

    fleet.push_back(std::move(ship));
    return true;
}

ShotResult Board::receiveShot(Coord target)
{
    if (!isInside(target))
    {
        return ShotResult::Invalid;
    }

    CellState& cell = grid[target.row][target.col];

    if (cell == CellState::Hit || cell == CellState::Miss)
    {
        return ShotResult::AlreadyShot;
    }

    if (cell == CellState::Empty)
    {
        cell = CellState::Miss;
        return ShotResult::Miss;
    }

    cell = CellState::Hit;
    Ship* hitShip = shipGrid[target.row][target.col];
    if (hitShip != nullptr)
    {
        hitShip->takeHit();
        if (hitShip->isSink())
        {
            return ShotResult::Sunk;
        }
    }

    return ShotResult::Hit;
}

bool Board::allSunk() const
{
    for (const auto& ship : fleet)
    {
        if (!ship->isSink())
        {
            return false;
        }
    }
    return true;
}

void Board::print(bool hideShips) const
{
    std::cout << "   ";
    for (int c = 1; c <= SIZE; ++c)
    {
        std::cout << c << (c < 10 ? "  " : " ");
    }
    std::cout << '\n';

    for (int r = 0; r < SIZE; ++r)
    {
        std::cout << static_cast<char>('A' + r) << "  ";

        for (int c = 0; c < SIZE; ++c)
        {
            char symbol = '.';
            switch (grid[r][c])
            {
            case CellState::Empty:
                symbol = '.';
                break;
            case CellState::Ship:
                symbol = hideShips ? '.' : 'S';
                break;
            case CellState::Hit:
                symbol = 'X';
                break;
            case CellState::Miss:
                symbol = 'O';
                break;
            }
            std::cout << symbol << "  ";
        }
        std::cout << '\n';
    }
}