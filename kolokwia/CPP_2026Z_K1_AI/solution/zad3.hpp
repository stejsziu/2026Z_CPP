#pragma once
#include <cstddef>

// Zadanie 3: szablon Tray<T, N> + addToTray

template <typename T, std::size_t N>
struct Tray
{
    T items[N];

    T total() const
    {
        T suma{};
        for (std::size_t i = 0; i < N; ++i)
            suma = suma + items[i];
        return suma;
    }
};

template <typename T, std::size_t N>
Tray<T, N + 1> addToTray(const Tray<T, N>& tray, const T& item)
{
    Tray<T, N + 1> wynik;
    for (std::size_t i = 0; i < N; ++i)
        wynik.items[i] = tray.items[i];
    wynik.items[N] = item;
    return wynik;
}
