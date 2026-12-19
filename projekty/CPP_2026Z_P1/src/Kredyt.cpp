#include "Kredyt.hpp"

Kredyt::Kredyt(double kwota, int czas_splaty)
{
    double oprocentowanie = double(czas_splaty) / c_max_czas / 10.; // od 0 do 10%
    m_dlug                = kwota * (1 + oprocentowanie);
    m_pozostale_raty      = czas_splaty;
}

double Kredyt::splac_rate()
{
    if (m_pozostale_raty == 0)
        return 0;

    double rata = m_dlug / m_pozostale_raty;
    m_dlug -= rata;
    --m_pozostale_raty;

    return rata;
}

double Kredyt::get_dlug()
{ return m_dlug; }
