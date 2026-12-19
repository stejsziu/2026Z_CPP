#pragma once

class Kredyt
{
public:
    Kredyt() = default;
    Kredyt(double kwota, int czas_splaty);

    double splac_rate();
    double get_dlug();

    static const int c_max_czas = 24; // max czas kredttu w miesiacach

private:
    int    m_pozostale_raty = 0;
    double m_dlug           = 0.;
};
