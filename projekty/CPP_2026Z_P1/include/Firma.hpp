#pragma once

#include <memory>

#include "Kredyt.hpp"
#include "Pracownik.hpp"

class Firma
{
public:
    Firma(); // stan poczatkowy: po 1 pracowniku kazdego typu + c_stan_poczatkowy na koncie

    void drukuj_pracownikow();
    void drukuj_stan();

    // przyjmuje dowolny typ pracownika; zwraca false gdy np. limit pracownikow
    bool zatrudnij(std::unique_ptr< Pracownik > p);

    bool wez_kredyt(double kwota, int czas_splaty);

    // wywolywane przez gre na koniec miesiaca
    void otrzymaj_przychod();
    void zaplac_wynagrodzenie();
    void splac_raty();

    double get_stan_konta();
    double get_zadluzenie(); // suma pozostalego dlugu ze wszystkich kredytow
    double wartosc_firmy();  // sredni przychod z ostatnich c_n_miesiecy

    static const int        c_max_prac        = 100;
    static const int        c_max_kredytow    = 20;
    static const int        c_n_miesiecy      = 3;  // N: z ilu miesiecy liczymy wartosc firmy
    static constexpr double c_max_zadluzenie  = 3.; // M: zadluzenie <= M * wartosc firmy
    static constexpr double c_stan_poczatkowy = 50000.;

private:
    // liczy pracownikow kazdego typu; wyniki zapisuje do argumentow
    void   policz_pracownikow(int& n_inz, int& n_mag, int& n_mkt, int& n_rob);
    double oblicz_przychod();

    double m_stan_konta = c_stan_poczatkowy;

    std::unique_ptr< Pracownik > m_prac[c_max_prac];
    int                          m_n_prac = 0;

    Kredyt m_kredyty[c_max_kredytow];
    int    m_n_kredytow = 0;

    double m_historia_przych[c_n_miesiecy] = {}; // ostatnie N przychodow (bufor cykliczny)
    int    m_n_miesiecy                    = 0;  // ile miesiecy juz minelo
};
