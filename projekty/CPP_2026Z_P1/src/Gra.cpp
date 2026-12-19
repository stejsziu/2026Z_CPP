#include "Gra.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <string>

#include "Inz.hpp"
#include "Mag.hpp"
#include "Mkt.hpp"
#include "RandomNameGenerator.hpp"
#include "Rob.hpp"

Gra::Gra()
{
    std::cout << "\n=== Symulator firmy ===\n"
              << "Cel: wartosc firmy pomniejszona o zadluzenie >= " << c_cel << ".\n"
              << "Przegrana: stan konta ponizej zera.\n\n";
    drukuj_pomoc();
    std::cout << "\n--- Miesiac " << m_miesiac << " ---\n";
    m_firma.drukuj_stan();
}

bool Gra::get_stan()
{ return m_stan; }

void Gra::drukuj_pomoc()
{
    std::cout << "Komendy:\n"
              << "  lp    - lista pracownikow\n"
              << "  zinz  - zatrudnij inzyniera   (wynagrodzenie " << Inz::c_wynagrodzenie << ")\n"
              << "  zmag  - zatrudnij magazyniera (wynagrodzenie " << Mag::c_wynagrodzenie << ")\n"
              << "  zmkt  - zatrudnij marketera   (wynagrodzenie " << Mkt::c_wynagrodzenie << ")\n"
              << "  zrob  - zatrudnij robotnika   (wynagrodzenie " << Rob::c_wynagrodzenie << ")\n"
              << "  kred  - wez kredyt\n"
              << "  stan  - pokaz stan firmy\n"
              << "  kt    - koniec tury\n"
              << "  pomoc - ta lista\n"
              << "  wyjdz - zakoncz gre\n";
}

void Gra::akcja_gracza()
{
    std::cout << "> ";
    std::string komenda;
    if (!(std::cin >> komenda)) // koniec wejscia (np. Ctrl+D) - konczymy gre
    {
        m_stan = false;
        return;
    }

    if (komenda == "lp")
        m_firma.drukuj_pracownikow();
    else if (komenda == "zinz")
    {
        if (m_firma.zatrudnij(std::make_unique< Inz >(getRandomName(), "MEiL")))
            std::cout << "Zatrudniono inzyniera.\n";
    }
    else if (komenda == "zmag")
    {
        if (m_firma.zatrudnij(std::make_unique< Mag >(getRandomName(), true)))
            std::cout << "Zatrudniono magazyniera.\n";
    }
    else if (komenda == "zmkt")
    {
        if (m_firma.zatrudnij(std::make_unique< Mkt >(getRandomName(), 100)))
            std::cout << "Zatrudniono marketera.\n";
    }
    else if (komenda == "zrob")
    {
        if (m_firma.zatrudnij(std::make_unique< Rob >(getRandomName(), 42.)))
            std::cout << "Zatrudniono robotnika.\n";
    }
    else if (komenda == "kred")
        wez_kredyt();
    else if (komenda == "stan")
        m_firma.drukuj_stan();
    else if (komenda == "kt")
        tick();
    else if (komenda == "pomoc")
        drukuj_pomoc();
    else if (komenda == "wyjdz")
        m_stan = false;
    else
        std::cout << "Nieznana komenda. Wpisz 'pomoc'.\n";
}

void Gra::wez_kredyt()
{
    double kwota;
    int    czas;

    std::cout << "Kwota: ";
    std::cin >> kwota;
    std::cout << "Czas splaty (1-" << Kredyt::c_max_czas << " mies.): ";
    std::cin >> czas;

    if (!std::cin) // wpisano np. litery zamiast liczby
    {
        std::cin.clear();                                                     // kasuje stan bledu
        std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n'); // wyrzuca reszte linii
        std::cout << "Niepoprawna liczba.\n";
        return;
    }

    if (m_firma.wez_kredyt(kwota, czas))
        std::cout << "Kredyt przyznany.\n";
}

void Gra::tick()
{
    m_firma.otrzymaj_przychod();
    m_firma.zaplac_wynagrodzenie();
    m_firma.splac_raty();
    ++m_miesiac;

    std::cout << "\n--- Miesiac " << m_miesiac << " ---\n";
    m_firma.drukuj_stan();

    if (m_firma.get_stan_konta() < 0.)
    {
        std::cout << "\nBANKRUCTWO! Przegrales po " << m_miesiac - 1 << " miesiacach.\n";
        m_stan = false;
    }
    else if (m_firma.wartosc_firmy() - m_firma.get_zadluzenie() >= c_cel)
    {
        std::cout << "\nWYGRANA! Osiagnales cel w " << m_miesiac - 1 << " miesiecy.\n";
        m_stan = false;
    }
}
