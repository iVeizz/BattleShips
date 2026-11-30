#pragma once
#include <string>
#include <vector>
#include <random>
#include "Board.h"

class Player
{
protected:
    std::string name;
    Board board;

public:
    Player(std::string name);
    virtual ~Player() = default;

    virtual void placeFleet() = 0;
    virtual Coord chooseTarget() = 0;
    virtual void notifyShotResult(Coord target, ShotResult result);

    Board& getBoard();
    const Board& getBoard() const;
    std::string getName() const;
};

class HumanPlayer : public Player
{
private:
    Coord readCoordFromUser() const;
    bool readOrientationFromUser() const;

public:
    HumanPlayer(std::string name);
    void placeFleet() override;
    Coord chooseTarget() override;
};

class AIPlayer : public Player
{
private:
    std::mt19937 rng;
    std::vector<Coord> targetQueue;

public:
    AIPlayer(std::string name);
    void placeFleet() override;
    Coord chooseTarget() override;
    void notifyShotResult(Coord target, ShotResult result) override;
};