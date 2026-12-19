#include "Inz.hpp"

Inz::Inz(std::string imie, std::string wydzial) : Pracownik{imie}, m_wydzial{wydzial}
{}

void Inz::print()
{ std::cout << "Inz " << this->get_imie() << ", wydzial: " << m_wydzial << '\n'; }

double Inz::get_wynagrodzenie()
{ return c_wynagrodzenie; }
