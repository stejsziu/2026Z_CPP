#pragma once

#include "Firma.hpp"

class Gra
{
public:
    Gra(); // wyswietla pomoc i stan poczatkowy firmy

    void akcja_gracza(); // wczytuje i wykonuje jedna komende
    bool get_stan();     // true = gra trwa, false = koniec gry

    static constexpr double c_cel = 100000.; // wygrana: wartosc firmy - zadluzenie >= c_cel

private:
    void tick(); // koniec miesiaca
    void drukuj_pomoc();
    void wez_kredyt();

    bool  m_stan    = true;
    int   m_miesiac = 1;
    Firma m_firma;
};
