#pragma once

#include "Pracownik.hpp"

class Inz : public Pracownik
{
public:
    Inz(std::string imie, std::string wydzial);

    void   print() override;
    double get_wynagrodzenie() override;

    static constexpr double c_wydajnosc     = 500.;  // CI
    static constexpr double c_wynagrodzenie = 5000.; // stale wynagrodzenie

private:
    std::string m_wydzial;
};
