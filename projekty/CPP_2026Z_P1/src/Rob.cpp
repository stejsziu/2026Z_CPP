#include "Rob.hpp"

Rob::Rob(std::string imie, double but) : Pracownik{imie}, m_but{but}
{}

void Rob::print()
{ std::cout << "Rob " << this->get_imie() << ", rozmiar buta: " << m_but << '\n'; }

double Rob::get_wynagrodzenie()
{ return c_wynagrodzenie; }
