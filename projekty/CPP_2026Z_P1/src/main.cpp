/*
cmake -S . -B build && cmake --build build && ./build/cpp-project
*/

#include "Gra.hpp"

int main()
{
    Gra gra;
    while (gra.get_stan())
        gra.akcja_gracza();
}
