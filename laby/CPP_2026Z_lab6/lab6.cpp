#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <print>
#include <algorithm>
#include <numeric>
#include "Human.hpp"
#include <list>
#include <random>
#include <array>

/*
https://ccfd.github.io/courses/cpp_inst06.html
g++ -std=c++23 -Wall -Wextra lab6.cpp -o lab6 && ./lab6
*/

namespace detail {
template <typename T>
requires std::floating_point<T> || std::integral<T>
struct rand_dist {};

template <std::integral T>
struct rand_dist<T> {
    using type = std::uniform_int_distribution<T>;
};

template <std::floating_point T>
struct rand_dist<T> {
    using type = std::uniform_real_distribution<T>;
};
}  // namespace detail

template <typename T>
requires std::floating_point<T> || std::integral<T>
using rand_dist_t = detail::rand_dist<T>::type;

//
template <typename T>
requires std::floating_point<T> || std::integral<T>
auto makeRandomVector(std::size_t size, T min, T max) {
    static std::mt19937 prng{std::random_device{}()};
    rand_dist_t<T> random_dist{min, max};

    std::vector<T> result;
    result.reserve(size);
    std::generate_n(std::back_inserter(result), size,
                    [&] { return random_dist(prng); });
    return result;
}

constexpr auto print_vector = [](const auto& vec) {
        for (const auto& el : vec) std::cout << el << ' ';
        std::cout << '\n';
    };

/* przyklad uzycia:
print_vector(makeRandomVector<int>(12, -2, 2));
*/

void zad1() {
    auto wektor = makeRandomVector<int>(12, 0, 10);
    print_vector(wektor);
    std::sort(wektor.begin(), wektor.end());
    print_vector(wektor);
}

void zad2() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);
    std::println("Liczba \"7\" wystapila {} razy.", std::count(wektor.begin(), wektor.end(), 7));
}

void zad3() {
    auto wektor = makeRandomVector<int>(24, 0, 10);
    print_vector(wektor);
    std::sort(wektor.begin(), wektor.end(), std::greater());
    print_vector(wektor);
}

bool wiekszaOd7(int x) {
    return x > 7;
}

void zad4() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);
    std::println("Liczba wieksza od \"7\" wystapila {} razy.", std::count_if(wektor.begin(), wektor.end(), wiekszaOd7));
}

int liczbaGlobalna;

bool czyWieksza(int el) {
    return el > liczbaGlobalna;
}

void zad5() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);

    std::print("Wpisz liczbe calkowita: ");
    std::cin >> liczbaGlobalna;
    std::println("Liczba wieksza od \"{}\" wystapila {} razy.", liczbaGlobalna, std::count_if(wektor.begin(), wektor.end(), czyWieksza));
}

class Porownywacz
{
    public:
        int liczba;

        bool operator()(int el) {
            return el > liczba;
        }
};

void zad6() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);

    int a;
    std::print("Wpisz liczbe calkowita: ");
    std::cin >> a;

    Porownywacz porownywacz;
    porownywacz.liczba = a;

    std::println("Liczba wieksza od \"{}\" wystapila {} razy.", a, std::count_if(wektor.begin(), wektor.end(), porownywacz));
}

void zad7() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);

    int a;
    std::print("Wpisz liczbe calkowita: ");
    std::cin >> a;

    std::println("Liczba wieksza od \"{}\" wystapila {} razy.", a, std::count_if(wektor.begin(), wektor.end(), [&](int el) { return el > a; }));
}

int main() {
    //zad1();
    //zad2();
    //zad3();
    //zad4();
    //zad5();
    //zad6();
    zad7();

    return 0;
}
