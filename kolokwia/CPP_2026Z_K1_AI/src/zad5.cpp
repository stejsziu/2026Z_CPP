#include "zad5.hpp"
#include "catch.hpp"

#include <vector>

TEST_CASE("Przyklad z tresci", "[zad5][2pkt]")
{
    std::vector< int > p{300, 500, 1200, 100, 2000, 700};
    CHECK(prepareMenu(p, 1000) == 2);
    CHECK(p == std::vector< int >{500, 300, 1200, 100, 2000, 700});
}

TEST_CASE("Reszta nieruszona", "[zad5][1pkt]")
{
    std::vector< int > p{1, 3, 2, 50, 9, 7, 8};
    CHECK(prepareMenu(p, 10) == 1);
    CHECK(p == std::vector< int >{3, 2, 1, 50, 9, 7, 8});
}

TEST_CASE("Pierwsza cena przekracza limit", "[zad5][1pkt]")
{
    std::vector< int > p{999, 1, 5, 3};
    CHECK(prepareMenu(p, 100) == 1);
    CHECK(p == std::vector< int >{999, 1, 5, 3});
}

TEST_CASE("Zadna cena nie przekracza limitu", "[zad5][1pkt]")
{
    std::vector< int > p{4, 9, 1, 7};
    CHECK(prepareMenu(p, 100) == 0);
    CHECK(p == std::vector< int >{9, 7, 4, 1});
}

TEST_CASE("Limit scisly i pusty wektor", "[zad5][1pkt]")
{
    std::vector< int > p{5, 10, 2, 11};
    CHECK(prepareMenu(p, 10) == 1); // ceny ŚCIŚLE większe od limitu
    CHECK(p == std::vector< int >{10, 5, 2, 11});
    std::vector< int > e;
    CHECK(prepareMenu(e, 5) == 0);
    CHECK(e.empty());
}
