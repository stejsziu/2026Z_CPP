#include "zad4.hpp"
#include "catch.hpp"

#include <list>
#include <stdexcept>
#include <vector>

static bool same(const std::list< Receipt >& got, const std::vector< Receipt >& want)
{
    if (got.size() != want.size())
        return false;
    auto it = got.begin();
    for (const auto& w : want)
    {
        if (it->customer != w.customer || it->amount != Approx(w.amount))
            return false;
        ++it;
    }
    return true;
}

TEST_CASE("Przyklad z tresci", "[zad4][2pkt]")
{
    const std::vector< Receipt > v{{"Ala", 100}, {"Ola", 20}, {"Ela", 50}};
    std::list< Receipt >         big;
    CHECK(collectBig(v, big, 50) == Approx(170.));
    CHECK(same(big, {{"Ela", 45}, {"Ala", 90}}));
}

TEST_CASE("Prog jest wliczony", "[zad4][1pkt]")
{
    const std::vector< Receipt > v{{"A", 30}, {"B", 29.99}};
    std::list< Receipt >         big;
    CHECK(collectBig(v, big, 30) == Approx(59.99));
    CHECK(same(big, {{"A", 27}}));
}

TEST_CASE("Dopisywanie na koniec listy", "[zad4][1pkt]")
{
    const std::vector< Receipt > v{{"X", 200}};
    std::list< Receipt >         big{{"stary", 1}};
    collectBig(v, big, 100);
    CHECK(same(big, {{"stary", 1}, {"X", 180}}));
}

TEST_CASE("Ujemna kwota rzuca", "[zad4][1pkt]")
{
    const std::vector< Receipt > v{{"A", 10}, {"B", -5}, {"C", 3}};
    std::list< Receipt >         big;
    CHECK_THROWS_AS(collectBig(v, big, 1), std::invalid_argument);
}

TEST_CASE("Przypadki brzegowe", "[zad4][1pkt]")
{
    const std::vector< Receipt > small{{"A", 1}, {"B", 2}, {"C", 3}};
    std::list< Receipt >         big;
    CHECK(collectBig(small, big, 10) == Approx(6.));
    CHECK(big.empty());

    const std::vector< Receipt > empty;
    CHECK(collectBig(empty, big, 10) == Approx(0.));
    CHECK(big.empty());

    const std::vector< Receipt > v{{"Ala", 100}, {"Ola", 20}};
    collectBig(v, big, 50);
    CHECK(v[0].amount == 100.); // rabat dotyczy kopii w liście, nie oryginału
}
