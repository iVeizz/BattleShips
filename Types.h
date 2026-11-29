#pragma once
#include <string>

struct Coord 
{
    int row, col;   
};

enum class CellState 
{ 
    Empty, 
    Ship, 
    Hit, 
    Miss 
};
enum class ShotResult 
{ 
    Invalid, 
    AlreadyShot,
    Miss, 
    Hit, 
    Sunk 
};