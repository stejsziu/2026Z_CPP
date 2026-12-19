#include "Mkt.hpp"

Mkt::Mkt(std::string imie, int follows) : Pracownik{imie}, m_follows{follows}
{}

void Mkt::print()
{ std::cout << "Mkt " << this->get_imie() << ", liczba obserwujacych: " << m_follows << '\n'; }

double Mkt::get_wynagrodzenie()
{ return c_wynagrodzenie; }
