#pragma once

#include <iostream>
#include <string>

class Pracownik
{
public:
    Pracownik(std::string imie) : m_imie{imie} {}
    virtual ~Pracownik() = default;

    virtual void   print()             = 0;
    virtual double get_wynagrodzenie() = 0;

    const std::string& get_imie() const { return m_imie; }

private:
    std::string m_imie;
};
