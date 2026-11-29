#pragma once
#include <string>

class Ship
{
protected:
    std::string nazwa;
    int dlugosc;
    int trafienia = 0;

public:
    Ship(std::string name, int size) : nazwa(name), dlugosc(size) {}
    virtual ~Ship() = default;

    int getSize() const { return dlugosc; }
    std::string getName() const { return nazwa; }
    void takeHit() { trafienia++; }
    bool isSink() const { return trafienia >= dlugosc; }
};

class Lotniskowiec : public Ship
{
public:
    Lotniskowiec() : Ship("Lotniskowiec", 5) {}
};

class Pancernik : public Ship
{
public:
    Pancernik() : Ship("Pancernik", 4) {}
};

class Krazownik : public Ship
{
public:
    Krazownik() : Ship("Krazownik", 3) {}
};

class OkretPodwodny : public Ship
{
public:
    OkretPodwodny() : Ship("Okret podwodny", 3) {}
};

class Niszczyciel : public Ship
{
public:
    Niszczyciel() : Ship("Niszczyciel", 2) {}
};