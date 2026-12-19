#include <iostream>
#include <vector>
#include <string>
#include <print>
#include <algorithm>
#include <numeric>
#include <random>
#include <functional>

/*
https://ccfd.github.io/courses/cpp_inst06.html
g++ -std=c++23 -Wall -Wextra cwiczenia.cpp -o cwiczenia && ./cwiczenia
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

// Cwiczenie I - szukanie identycznych sasiadow
void cwiczenie1() {
    std::string tekst;
    std::print("Wpisz ciag znakow: ");
    std::cin >> tekst;

    if (std::adjacent_find(tekst.begin(), tekst.end()) != tekst.end())
        std::println("1");
    else
        std::println("0");
}

// Cwiczenie V - sortowanie podciagu
void cwiczenie5() {
    auto wektor = makeRandomVector<int>(10, 0, 10);
    print_vector(wektor);

    auto siodemka = std::find(wektor.begin(), wektor.end(), 7);
    std::sort(wektor.begin(), siodemka);

    print_vector(wektor);
}

// Cwiczenie VIII - czy jakis element spelnia warunek
void cwiczenie8() {
    auto wektor = makeRandomVector<double>(10, -1.0, 1.0);
    print_vector(wektor);

    bool jest = std::any_of(wektor.begin(), wektor.end(), [](double x) { return x > 0.9; });

    if (jest)
        std::println("Jest liczba wieksza od 0.9");
    else
        std::println("Nie ma liczby wiekszej od 0.9");
}

// Cwiczenie XI - indeksy sortowania
template <typename ConstIt, typename Comp>
std::vector<size_t> sorted_indices(ConstIt first, ConstIt last, Comp compare) {
    std::vector<size_t> indeksy(std::distance(first, last));
    std::iota(indeksy.begin(), indeksy.end(), 0);

    std::sort(indeksy.begin(), indeksy.end(), [&](size_t i, size_t j) {
        return compare(first[i], first[j]);
    });

    return indeksy;
}

void cwiczenie11() {
    std::vector<unsigned> wektor = {1, 10, 2, 9, 3, 8, 4, 7, 5, 6};
    print_vector(wektor);

    auto indeksy = sorted_indices(wektor.begin(), wektor.end(), std::less<unsigned>{});
    print_vector(indeksy);
}

int main() {
    //cwiczenie1();
    //cwiczenie5();
    //cwiczenie8();
    //cwiczenie11();

    return 0;
}
