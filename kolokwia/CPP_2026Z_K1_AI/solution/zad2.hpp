#pragma once
#include <stdexcept>

// Zadanie 2: Drink, Espresso, Tea, drinkEspresso

class Drink
{
public:
    virtual ~Drink() = default;
    virtual double caffeine() const = 0;
};

class Espresso : public Drink
{
public:
    Espresso(int shots) : shots_{shots} {}
    double caffeine() const override { return 63.0 * shots_; }

private:
    int shots_;
};

class Tea : public Drink
{
public:
    Tea(double minutes) : minutes_{minutes} {}
    double caffeine() const override { return 8.0 * minutes_; }

private:
    double minutes_;
};

double drinkEspresso(Drink* d)
{
    if (dynamic_cast<Espresso*>(d)) {
        double wynik = d->caffeine();
        delete d;
        return wynik;
    }
    throw std::logic_error{"to nie espresso"};
}
