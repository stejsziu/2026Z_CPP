#include <iostream>
#include <stdexcept>
#include <typeinfo>
#include <vector>
#include <string>
#include <utility>
#include <print>
#include <algorithm>
#include <numeric>
#include <list>
#include <random>
#include <array>
#include <stdexcept>

/*
https://ccfd.github.io/courses/cpp_inst07.html
g++ -std=c++23 -Wall -Wextra lab7.cpp -o lab7 && ./lab7
*/

constexpr auto print_vector = [](const auto& vec) {
        for (const auto& el : vec) std::cout << el << ' ';
        std::cout << '\n';
    };

void zad1() {
    try {
        std::vector<int> wektorek(100, 0);
        print_vector(wektorek);

        int idx;
        std::cout << "Wpisz indeks: ";
        std::cin >> idx;

        std::println("pod tym indeksem kryje sie liczba: {}", wektorek.at(idx));
    }
    catch (...) {
        std::println("Zostal rzucony wyjatek!");
    }

    std::println("Program dziala dalej.");
}

void zad2() {
    try {
        std::vector<int> wektorek(100, 0);
        print_vector(wektorek);

        int idx;
        std::cout << "Wpisz indeks: ";
        std::cin >> idx;

        std::println("pod tym indeksem kryje sie liczba: {} (no way)", wektorek.at(idx));
    }
    catch (const std::out_of_range& bad_idx) {
        std::println("Nie umiesz liczyc! jestes poza wektorem. Terminal chce z toba porozmawiac na ten temat:");
        std::println("\t{}", bad_idx.what());
        std::println("Terminal dzwoni - Odbierasz?");
    }
    catch (...) {
        std::println("Wstyd!");
    }

    std::println("\n***Dalsze dzialanie programu***\n");
}

void zad3() {
    struct B {
        virtual void dummy() = 0;
    };
    struct D1 : B {
        void dummy() override {}
    };
    struct D2 : B {
        void dummy() override {}
    };

    try {
        std::vector<int> wektorek(100, 0);
        print_vector(wektorek);
        int idx;
        std::cout << "Wpisz indeks: ";
        std::cin >> idx;
        std::println("pod tym indeksem kryje sie liczba: {} (no way)", wektorek.at(idx));

        D2 obiekt;
        B& referencja = obiekt;
        D1& zleRzutowanie = dynamic_cast<D1&>(referencja);
        zleRzutowanie.dummy();
        std::println("Rzutowanie sie udalo");
    }
    catch (const std::out_of_range& bad_idx) {
        std::println("Slaby indeks se wybrales");
        std::println("\t{}", bad_idx.what());
    }
    catch (const std::bad_cast& slaby_podcast) {
        std::println("Matko jedyna... NIEE ty idziesz do domu...");
        std::println("\t{}", slaby_podcast.what());
    }
    catch (...) {
        std::println("Wstyd!");
    }

    std::println("\n***Dalsze dzialanie programu***\n");
}

void zad4() {
    struct B {
        virtual void dummy() = 0;
    };
    struct D1 : B {
        void dummy() override {}
    };
    struct D2 : B {
        void dummy() override {}
    };

    try {
        std::vector<int> wektorek(100, 0);
        print_vector(wektorek);
        int idx;
        std::cout << "Wpisz indeks: ";
        std::cin >> idx;
        std::println("pod tym indeksem kryje sie liczba: {} (no way)", wektorek.at(idx));

        D2 obiekt;
        B& referencja = obiekt;
        D1& zleRzutowanie = dynamic_cast<D1&>(referencja);
        zleRzutowanie.dummy();
        std::println("Rzutowanie sie udalo");
    }
    catch (const std::exception& bad_code) {
        std::println("\t{}", bad_code.what());
    }
    catch (...) {
        std::println("Wstyd!");
    }

    std::println("\n***Dalsze dzialanie programu***\n");
}

double podziel(int licznik, int mianownik){
    if (mianownik == 0)
        throw 0;
    return (double)licznik / (double)mianownik;
}

void zad5() {
    try{
        std::println("Pierwsze dobre dzialanie = {}", podziel(1,5));
        podziel(1, 0);
    }
    catch (int chybaZero) { std::println("Upsi! zmienna chybaZero = {}", chybaZero); }
    catch (...) {  }
}

class Informer {
public:
    std::string nazwa;

    Informer(std::string n) {
        nazwa = n;
        std::println("Konstruktor: {}", nazwa);
    }

    ~Informer() {
        std::println("Destruktor: {}", nazwa);
    }
};

void zad6() {
    Informer przedTry("przed try");

    try {
        Informer wTry("w try");
        std::println("Wynik = {}", podziel(1, 5));
        std::println("Zaraz dziele przez zero...");
        std::println("Wynik = {}", podziel(1, 0));
        std::println("Tego nie zobaczysz");
    }
    catch (int chybaZero) {
        std::println("Catch: zlapano wyjatek o wartosci {}", chybaZero);
    }

    std::println("Koniec zad6");
}



int main() {
    //zad1();
    //zad2();
    //zad3();
    //zad4();
    //zad5();
    zad6();

    return 0;
}
