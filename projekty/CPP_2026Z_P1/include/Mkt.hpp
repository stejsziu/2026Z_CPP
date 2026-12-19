#pragma once

#include "Pracownik.hpp"

class Mkt : public Pracownik
{
public:
    Mkt(std::string imie, int follows);

    void   print() override;
    double get_wynagrodzenie() override;

    static constexpr double c_wydajnosc     = 15.;   // CMkt
    static constexpr double c_wynagrodzenie = 4000.; // stale wynagrodzenie

private:
    int m_follows;
};
