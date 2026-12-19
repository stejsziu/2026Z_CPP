#include "zad4.hpp"
#include "catch.hpp"

#include <list>
#include <vector>

static bool same(const std::vector< Brush >& got, const std::vector< Brush >& want)
{
    if (got.size() != want.size())
        return false;
    for (std::size_t i = 0; i < want.size(); ++i)
        if (got[i].handle_length != want[i].handle_length || got[i].num_bristles != want[i].num_bristles)
            return false;
    return true;
}

TEST_CASE("Przyklad podstawowy", "[zad4][2pkt]")
{
    const std::list< Brush > box{{5, 100}, {12, 80}, {8, 60}, {15, 40}};
    std::vector< Brush >     s, l;
    repackageBrushes(box, s, l);
    CHECK(same(s, {{8, 57}, {5, 97}}));
    CHECK(same(l, {{12, 77}}));
}

TEST_CASE("Wierzchni pedzel wypada", "[zad4][1pkt]")
{
    const std::list< Brush > box{{1, 10}, {2, 20}, {3, 30}};
    std::vector< Brush >     s, l;
    repackageBrushes(box, s, l);
    CHECK(same(s, {{2, 17}, {1, 7}}));
    CHECK(l.empty());
}

TEST_CASE("Raczka 10 jest dluga", "[zad4][1pkt]")
{
    const std::list< Brush > box{{10, 50}, {9, 50}, {0, 0}};
    std::vector< Brush >     s, l;
    repackageBrushes(box, s, l);
    CHECK(same(s, {{9, 47}}));
    CHECK(same(l, {{10, 47}}));
}

TEST_CASE("Dopisywanie na koniec wektorow", "[zad4][1pkt]")
{
    const std::list< Brush > box{{3, 30}, {20, 20}, {99, 99}};
    std::vector< Brush >     s{{1, 1}}, l{{50, 50}};
    repackageBrushes(box, s, l);
    CHECK(same(s, {{1, 1}, {3, 27}}));
    CHECK(same(l, {{50, 50}, {20, 17}}));
}

TEST_CASE("Przypadki brzegowe", "[zad4][1pkt]")
{
    const std::list< Brush > one{{5, 5}};
    std::vector< Brush >     s, l;
    repackageBrushes(one, s, l);
    CHECK(s.empty());
    CHECK(l.empty());

    const std::list< Brush > empty;
    repackageBrushes(empty, s, l);
    CHECK(s.empty());
    CHECK(l.empty());
}
