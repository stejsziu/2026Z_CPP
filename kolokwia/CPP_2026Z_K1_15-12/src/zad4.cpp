#include "zad4.hpp"
#include "catch.hpp"

#include <list>
#include <type_traits>
#include <vector>

static bool same(const std::list< Triangle >& got, const std::vector< Triangle >& want)
{
    if (got.size() != want.size())
        return false;
    auto it = got.begin();
    for (const auto& w : want)
    {
        if (it->a != w.a || it->b != w.b || it->c != w.c)
            return false;
        ++it;
    }
    return true;
}

TEST_CASE("Typ zwracany", "[zad4][1pkt]")
{
    const std::list< Triangle > in;
    CHECK(std::is_same_v< decltype(filterTriangles(in)), std::list< Triangle > >);
}

TEST_CASE("Odwrotna kolejnosc", "[zad4][2pkt]")
{
    const std::list< Triangle > in{{3, 4, 5}, {2, 2, 3}, {5, 5, 5}};
    CHECK(same(filterTriangles(in), {{5, 5, 5}, {2, 2, 3}, {3, 4, 5}}));
}

TEST_CASE("Filtrowanie niepoprawnych", "[zad4][1pkt]")
{
    const std::list< Triangle > in{{3, 4, 5}, {1, 1, 5}, {2, 2, 3}, {10, 1, 1}};
    CHECK(same(filterTriangles(in), {{2, 2, 3}, {3, 4, 5}}));
}

TEST_CASE("Kazdy bok sprawdzany", "[zad4][1pkt]")
{
    // najdłuższy bok na każdej pozycji
    const std::list< Triangle > in{{9, 1, 1}, {1, 9, 1}, {1, 1, 9}, {4, 3, 2}};
    CHECK(same(filterTriangles(in), {{4, 3, 2}}));
}

TEST_CASE("Przypadki brzegowe", "[zad4][1pkt]")
{
    const std::list< Triangle > empty;
    CHECK(filterTriangles(empty).empty());
    const std::list< Triangle > bad{{1, 2, 10}, {100, 1, 1}};
    CHECK(filterTriangles(bad).empty());
    CHECK(bad.size() == 2u);
}
