#pragma once
#include <cstddef>
#include <functional>

// Zadanie 3: szablon HashWrapper + specjalizacja dla void


// Szablon ogólny: działa dla dowolnego T, dla którego istnieje std::hash<T>
template <typename T>
class HashWrapper
{
public:
    std::size_t operator()(const T& wartosc) const
    {
        return std::hash<T>{}(wartosc);   // tworzymy obiekt std::hash<T> i od razu go wołamy
    }
};

// Pełna specjalizacja dla void (jak S<double> w lab4)
template <>
class HashWrapper<void>
{
public:
    std::size_t operator()() const
    {
        return 0;
    }
};
