#include "Firma.hpp"

#include <iostream>
#include <utility>

#include "Inz.hpp"
#include "Mag.hpp"
#include "Mkt.hpp"
#include "RandomNameGenerator.hpp"
#include "Rob.hpp"

Firma::Firma()
{
    zatrudnij(std::make_unique< Inz >(getRandomName(), "MEiL"));
    zatrudnij(std::make_unique< Mag >(getRandomName(), true));
    zatrudnij(std::make_unique< Mkt >(getRandomName(), 100));
    zatrudnij(std::make_unique< Rob >(getRandomName(), 42.));
}

// ---------- pracownicy ----------

bool Firma::zatrudnij(std::unique_ptr< Pracownik > p)
{
    if (m_n_prac >= c_max_prac)
    {
        std::cout << "Osiagnieto limit pracownikow (" << c_max_prac << ")!\n";
        return false;
    }
    m_prac[m_n_prac] = std::move(p); // unique_ptr nie da sie skopiowac, tylko przeniesc
    ++m_n_prac;
    return true;
}

void Firma::policz_pracownikow(int& n_inz, int& n_mag, int& n_mkt, int& n_rob)
{
    n_inz = 0;
    n_mag = 0;
    n_mkt = 0;
    n_rob = 0;

    for (int i = 0; i < m_n_prac; ++i)
    {
        Pracownik* p = m_prac[i].get(); // zwykly wskaznik do obiektu trzymanego przez unique_ptr

        // dynamic_cast zwraca nullptr, jesli obiekt nie jest danego typu
        if (dynamic_cast< Inz* >(p) != nullptr)
            ++n_inz;
        else if (dynamic_cast< Mag* >(p) != nullptr)
            ++n_mag;
        else if (dynamic_cast< Mkt* >(p) != nullptr)
            ++n_mkt;
        else if (dynamic_cast< Rob* >(p) != nullptr)
            ++n_rob;
    }
}

void Firma::drukuj_pracownikow()
{
    for (int i = 0; i < m_n_prac; ++i)
    {
        m_prac[i]->print();
        std::cout << "    wynagrodzenie: " << m_prac[i]->get_wynagrodzenie() << '\n';
    }
}

// ---------- kredyty ----------

bool Firma::wez_kredyt(double kwota, int czas_splaty)
{
    if (kwota <= 0.)
    {
        std::cout << "Kwota musi byc dodatnia.\n";
        return false;
    }
    if (czas_splaty < 1 || czas_splaty > Kredyt::c_max_czas)
    {
        std::cout << "Czas splaty musi byc od 1 do " << Kredyt::c_max_czas << " miesiecy.\n";
        return false;
    }
    if (m_n_kredytow >= c_max_kredytow)
    {
        std::cout << "Osiagnieto limit kredytow (" << c_max_kredytow << ").\n";
        return false;
    }

    Kredyt nowy{kwota, czas_splaty};
    double limit = c_max_zadluzenie * wartosc_firmy();
    if (get_zadluzenie() + nowy.get_dlug() > limit)
    {
        std::cout << "Za duze zadluzenie! Maksymalnie mozesz byc winny " << limit << ".\n";
        return false;
    }

    m_kredyty[m_n_kredytow] = nowy;
    ++m_n_kredytow;
    m_stan_konta += kwota;
    return true;
}

double Firma::get_zadluzenie()
{
    double suma = 0.;
    for (int i = 0; i < m_n_kredytow; ++i)
        suma += m_kredyty[i].get_dlug();
    return suma;
}

void Firma::splac_raty()
{
    for (int i = 0; i < m_n_kredytow; ++i)
        m_stan_konta -= m_kredyty[i].splac_rate(); // splacony kredyt zwraca 0
}

// ---------- pieniadze ----------

double Firma::oblicz_przychod()
{
    int n_inz, n_mag, n_mkt, n_rob;
    policz_pracownikow(n_inz, n_mag, n_mkt, n_rob);

    double pojemnosc         = n_mag * Mag::c_wydajnosc;
    double cena              = n_inz * Inz::c_wydajnosc;
    double popyt             = n_mkt * Mkt::c_wydajnosc;
    double mozliwa_produkcja = n_rob * Rob::c_wydajnosc;

    double produkcja = (mozliwa_produkcja < pojemnosc) ? mozliwa_produkcja : pojemnosc;
    double sprzedaz  = (popyt < produkcja) ? popyt : produkcja;

    return sprzedaz * cena;
}

void Firma::otrzymaj_przychod()
{
    double przychod = oblicz_przychod();
    m_stan_konta += przychod;

    // zapisujemy w buforze cyklicznym: najstarszy wpis jest nadpisywany
    m_historia_przych[m_n_miesiecy % c_n_miesiecy] = przychod;
    ++m_n_miesiecy;
}

void Firma::zaplac_wynagrodzenie()
{
    for (int i = 0; i < m_n_prac; ++i)
        m_stan_konta -= m_prac[i]->get_wynagrodzenie(); // polimorfizm
}

double Firma::wartosc_firmy()
{
    // na poczatku gry jest mniej niz N miesiecy historii - liczymy srednia z tego, co jest
    int ile = (m_n_miesiecy < c_n_miesiecy) ? m_n_miesiecy : c_n_miesiecy;
    if (ile == 0)
        return 0.;

    double suma = 0.;
    for (int i = 0; i < ile; ++i)
        suma += m_historia_przych[i];
    return suma / ile;
}

double Firma::get_stan_konta()
{ return m_stan_konta; }

void Firma::drukuj_stan()
{
    int n_inz, n_mag, n_mkt, n_rob;
    policz_pracownikow(n_inz, n_mag, n_mkt, n_rob);

    std::cout << "Stan konta:      " << m_stan_konta << '\n'
              << "Wartosc firmy:   " << wartosc_firmy() << '\n'
              << "Zadluzenie:      " << get_zadluzenie() << '\n'
              << "Pracownicy:      " << n_inz << " inz, " << n_mag << " mag, " << n_mkt << " mkt, " << n_rob
              << " rob\n";
}
