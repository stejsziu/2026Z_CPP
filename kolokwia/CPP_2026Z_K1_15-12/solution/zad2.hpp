#pragma once
#include <numbers>   // std::numbers::pi
#include <stdexcept>

// Zadanie 2: Figura, Kwadrat, Kolo, poleKwadratu

class Figura
{
    public:
        virtual ~Figura() {}

        virtual double pole() const = 0;
};

class Kwadrat : public Figura
{
    public:
        Kwadrat(double bok) : m_bok{bok} {}
        virtual ~Kwadrat() {}

        double pole() const override { return m_bok * m_bok; }

    private:
        double m_bok;
};


class Kolo : public Figura
{
    public:
        Kolo(double promien) : m_promien{promien} {}
        virtual ~Kolo() {}

        double pole() const override { return std::numbers::pi * m_promien * m_promien; }

    private:
        double m_promien;
};

double poleKwadratu(Figura* figa) {
    if ( dynamic_cast<Kwadrat*>(figa) )
        return figa->pole();
    else
        throw std::logic_error{"No chyba nie"};
}
