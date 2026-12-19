#ifndef KOLOKWIUM_ALLOC_COUNTER_HPP
#define KOLOKWIUM_ALLOC_COUNTER_HPP

// Liczy żywe alokacje (new/delete), żeby testy mogły sprawdzić,
// czy obiekt został zwolniony (albo czy nie został zwolniony za wcześnie).

#include <cstdlib>
#include <new>

inline long live_allocations = 0;

void* operator new(std::size_t n)
{
    if (void* p = std::malloc(n ? n : 1))
    {
        ++live_allocations;
        return p;
    }
    throw std::bad_alloc{};
}
void operator delete(void* p) noexcept
{
    if (p)
    {
        --live_allocations;
        std::free(p);
    }
}
void operator delete(void* p, std::size_t) noexcept
{
    ::operator delete(p);
}

#endif // KOLOKWIUM_ALLOC_COUNTER_HPP
