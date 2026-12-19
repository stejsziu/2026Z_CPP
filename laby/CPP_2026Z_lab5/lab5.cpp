#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <print>
#include "Human.hpp"
#include <list>

/*
https://ccfd.github.io/courses/cpp_inst05.html
g++ -std=c++23 -Wall -Wextra lab5.cpp -o lab5 && ./lab5
*/

std::vector<int> wektorek;
std::vector<int> wektorek10042{100, 42};

void zadania1do3() {
    std::println("dlugosc: {}, pojemnosc: {}", wektorek.size(), wektorek.capacity());

    for(int i = 0; i < 100; i++)
    {
        wektorek.emplace_back(3);
        std::println("dlugosc: {}, pojemnosc: {}, adres pierwszego elementu: {}",
        wektorek.size(), wektorek.capacity(), static_cast<void*>(&wektorek[0]));
    }

    std::println("dlugosc: {}, pojemnosc: {}", wektorek10042.size(), wektorek10042.capacity());
}

bool wczytajDane(std::string& imie, unsigned int& wiek, bool& psy, bool& koty){
    std::print("Imie (\"koniec\" konczy): ");
    if (!(std::cin >> imie) || imie == "koniec")
        return false;

    std::print("Wiek: ");
    std::cin >> wiek;
    std::print("Lubi psy? (1/0): ");
    std::cin >> psy;
    std::print("Lubi koty? (1/0): ");
    std::cin >> koty;

    return static_cast<bool>(std::cin);
}

void zadanie4(){
    std::vector<Human> ludzie;

    std::string  imie;
    unsigned int wiek = 0;
    bool psy  = false;
    bool koty = false;

    while (wczytajDane(imie, wiek, psy, koty))
        ludzie.emplace_back(std::move(imie), wiek, psy, koty);

    std::println("\nW wektorze jest {} osob:", ludzie.size());
    for (const Human& h : ludzie)
        std::println("  {} ({} lat){}", h.getName(), h.getAge(), h.isMonster() ? " - potwor!" : "");
}

void wypiszLudzi(const std::vector<Human>& ludzie){
    std::println("W wektorze jest {} osob:", ludzie.size());
    for (const Human& h : ludzie)
        std::println("  {}", h.getName());
}

// Zadanie 5: wpisanie "pop" usuwa ostatni element wektora
// Zadanie 6: po kazdej zmianie wypisujemy imiona, zeby sprawdzic dzialanie
void zadanie5i6(){
    std::vector<Human> ludzie;

    std::string  imie;
    unsigned int wiek = 0;
    bool psy  = false;
    bool koty = false;

    while (true) {
        std::print("Imie (\"pop\" usuwa ostatniego, \"koniec\" konczy): ");
        std::cin >> imie;
        if (imie == "koniec")
            break;

        if (imie == "pop") {
            if (ludzie.empty())
                std::println("Wektor jest pusty, nie ma czego usuwac.");
            else {
                std::println("Usuwam: {}", ludzie.back().getName());
                ludzie.pop_back();
            }
        } else {
            std::print("Wiek: ");
            std::cin >> wiek;
            std::print("Lubi psy? (1/0): ");
            std::cin >> psy;
            std::print("Lubi koty? (1/0): ");
            std::cin >> koty;
            if (!std::cin)
                break;
            ludzie.emplace_back(std::move(imie), wiek, psy, koty);
        }

        wypiszLudzi(ludzie);
    }
}

void zadanie7do11() {
    std::list<int> lista;
    lista.emplace_back(1);
    lista.emplace_back(3);
    std::println("pierwszy element: {}, ostatni element: {}", lista.front(), lista.back());
    std::println("adres na pierwszy element: {}, adres na ostatni element: {}", static_cast<void*>(&lista.front()), static_cast<void*>(&lista.back()));
    for(int i = 0; i<3; i++)
        lista.emplace_front(10);
    std::println("adres na pierwszy element: {}, adres na ostatni element: {}", static_cast<void*>(&lista.front()), static_cast<void*>(&lista.back()));
}

// Zadanie 12: zadanie 6 (wypisanie imion z wektora), ale petla for po iteratorach
void wypiszLudziIteratorem(const std::vector<Human>& ludzie){
    std::println("W wektorze jest {} osob:", ludzie.size());
    for (std::vector<Human>::const_iterator it = ludzie.begin(); it != ludzie.end(); ++it)
        std::println("  {}", it->getName());
}

void zadanie12() {
    std::vector<Human> ludzie;
    ludzie.emplace_back("Ala", 20, true, false);
    ludzie.emplace_back("Ola", 30, false, false);
    ludzie.emplace_back("Ela", 5, true, true);

    wypiszLudziIteratorem(ludzie);

    ludzie.pop_back();
    wypiszLudziIteratorem(ludzie);
}

void zadanie13do16() {
    //zad 10 powtorka
    std::list<int> lista;
    lista.emplace_back(1);
    lista.emplace_back(3);
    std::println("pierwszy element: {}, ostatni element: {}", lista.front(), lista.back());
    std::println("adres na pierwszy element: {}, adres na ostatni element: {}", static_cast<void*>(&lista.front()), static_cast<void*>(&lista.back()));
    for(int i = 0; i<3; i++)
        lista.emplace_front(10);
    std::println("adres na pierwszy element: {}, adres na ostatni element: {}", static_cast<void*>(&lista.front()), static_cast<void*>(&lista.back()));

    std::println("");
    // zad 13
    std::println("Wszystkie elementy:");
    std::list<int>::iterator listonosz = lista.begin();
    int n = lista.size();
    for(int i = 0; i < n; i++)
    {
        std::println("{}", *listonosz);
        listonosz++;
    }

    std::println("");
    // zad 14
    std::list<int>::iterator listonoszKoncowy = lista.end();
    for(listonoszKoncowy--; listonoszKoncowy != lista.begin(); listonoszKoncowy--)
        std::println("{}", *listonoszKoncowy);
    std::println("{}", *lista.begin());

    std::println("");
    // zad 15
    std::list<int>::const_reverse_iterator listonoszOdwrocony = lista.rbegin();
    for(; listonoszOdwrocony != lista.rend(); ++listonoszOdwrocony)
        std::println("{}", *listonoszOdwrocony);

    std::println("");
    //zad16
    std::list<int>::reverse_iterator listonoszOdwroconyZmienny = lista.rbegin();
    for(; listonoszOdwroconyZmienny != lista.rend(); ++listonoszOdwroconyZmienny)
    {
        ++ *listonoszOdwroconyZmienny;
        std::println("{}", *listonoszOdwroconyZmienny);
    }

    //zad 17
    std::println("");
    for (auto it = lista.begin(); it != lista.end(); ++it)
        std::println("{}", *it);

    std::println("");
    for (auto listek : lista)
        std::println("{}", listek);
}



int main() {

    // zadania1do3();
    // zadanie4();
    // zadanie5i6();
    //zadanie7do11();
    //zadanie12();
    zadanie13do16();

    return 0;
}
