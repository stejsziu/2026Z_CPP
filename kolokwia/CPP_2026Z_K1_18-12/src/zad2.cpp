#include "zad2.hpp"
#include "catch.hpp"

TEST_CASE("Zadanie 2", "[zad2][7pkt]")
{
    Novel n{"Author", "Title", 2001, 400};
    Poems p{"Author", "Title", 1965, 96};
    CHECK(n.timeToRead() == 200);
    CHECK(p.timeToRead() == 585);
    unsigned i = 0;
    CHECK(estimateTime(n, i) == 200);
    CHECK(i == 1);
    CHECK(estimateTime(p, i) == 585);
    CHECK(i == 1);
}
