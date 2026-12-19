#pragma once
#include "Stocznia.hpp"

//cmake -S . -B build && cmake --build build && ./build/zal

unsigned int transportujFlota(unsigned int towarZadany)
{
    Stocznia stocznia{};

    unsigned int towarSumaTeraz = 0;
    unsigned int zaglowceLiczba = 0;

    while (towarSumaTeraz < towarZadany)
    {
        // sumujemy towar
        Statek* stateczek = stocznia();
        towarSumaTeraz += stateczek->transportuj();

        // liczymy statki wedlug typu
        if (dynamic_cast<Zaglowiec*>(stateczek))
            ++zaglowceLiczba;

        delete stateczek;
    }

    return zaglowceLiczba;
}
