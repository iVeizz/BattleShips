# Battleships in C++ 🚢

Console version of the classic Battleships game written in C++. Made as a project for my Object-Oriented Programming course (3rd semester of CS).

## What's inside?
* **OOP stuff:** Used inheritance and polymorphism with an abstract `Player` base class and two derived classes: `HumanPlayer` and `AIPlayer`.
* **Bot logic:** The AI uses `std::mt19937` to pick random shots and a `targetQueue` to finish off ships once it hits one.
* **Board & Ships:** Separate classes (`Board`, `Ship`) and custom structs (`Types.h`) to handle the grid, ship placement, and hit detection.

## How to run it
*(Coming soon once `main.cpp` is ready)* — will require a C++17 compiler.


## Project status (Work in progress)
* [x] Headers & types (`Types.h`, `Ship.h`, `Board.h`, `Player.h`)
* [x] Board implementation (`Board.cpp`)
* [ ] Player & AI implementation (`Player.cpp`)
* [ ] Main game loop (`main.cpp`)

