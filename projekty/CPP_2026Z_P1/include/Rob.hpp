#pragma once

#include "Pracownik.hpp"

class Rob : public Pracownik
{
public:
    Rob(std::string imie, double but);

    void   print() override;
    double get_wynagrodzenie() override;

    static constexpr double c_wydajnosc     = 10.;   // CR
    static constexpr double c_wynagrodzenie = 2000.; // stale wynagrodzenie

private:
    double m_but;
};
