#include "Mag.hpp"

Mag::Mag(std::string imie, bool obsgl_widl) : Pracownik{imie}, m_obsgl_widl{obsgl_widl}
{}

void Mag::print()
{ std::cout << "Mag (Palladyn) " << this->get_imie() << ", (?) obsluga wozka: " << m_obsgl_widl << '\n'; }

double Mag::get_wynagrodzenie()
{ return c_wynagrodzenie; }
