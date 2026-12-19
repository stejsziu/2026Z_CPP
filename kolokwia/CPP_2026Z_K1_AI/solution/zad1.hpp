#pragma once
#include <string>

// Zadanie 1: klasa Coffee + operator +

class Coffee
{
public:
    Coffee(const std::string& name, int shots, double price)
        : name_{name}, shots_{shots}, price_{price}
    {
        ++num_coffees;
    }

    static int numCoffees() { return num_coffees; }

    std::string getName() const { return name_; }
    int getShots() const { return shots_; }
    double getPrice() const { return price_; }

private:
    std::string name_;
    int shots_;
    double price_;
    static int num_coffees;
};

int Coffee::num_coffees = 0;

Coffee operator+(const Coffee& c, int extra)
{
    return Coffee{c.getName(), c.getShots() + extra, c.getPrice() + 2.5 * extra};
}
