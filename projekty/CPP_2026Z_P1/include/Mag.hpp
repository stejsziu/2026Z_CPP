#pragma once

#include "Pracownik.hpp"

class Mag : public Pracownik
{
public:
    Mag(std::string imie, bool obsgl_widl);

    void   print() override;
    double get_wynagrodzenie() override;

    static constexpr double c_wydajnosc     = 30.;   // CMag
    static constexpr double c_wynagrodzenie = 3000.; // stale wynagrodzenie

private:
    bool m_obsgl_widl;
};
