#include "zad3.hpp"
#include "catch.hpp"

#include <string>
#include <type_traits>

TEST_CASE("Pole items", "[zad3][1pkt]")
{
    const Tray< int, 3 > t{1, 2, 3};
    CHECK(t.items[0] == 1);
    CHECK(t.items[2] == 3);
    CHECK(sizeof(t) == 3 * sizeof(int)); // statyczna tablica N elementów, bez dodatkowych pól
}

TEST_CASE("total dla liczb", "[zad3][1pkt]")
{
    const Tray< int, 3 > t{1, 2, 3};
    CHECK(t.total() == 6);
    const Tray< double, 2 > u{1.5, 2.25};
    CHECK(u.total() == Approx(3.75));
}

TEST_CASE("total dla std::string", "[zad3][1pkt]")
{
    const Tray< std::string, 3 > t{"ab", "cd", "e"};
    CHECK(t.total() == "abcde");
}

TEST_CASE("addToTray - typ zwracany", "[zad3][2pkt]")
{
    const Tray< int, 3 > t{1, 2, 3};
    CHECK(std::is_same_v< decltype(addToTray(t, 10)), Tray< int, 4 > >);
}

TEST_CASE("addToTray - elementy", "[zad3][1pkt]")
{
    const Tray< int, 3 > t{1, 2, 3};
    const auto           u = addToTray(t, 10);
    CHECK(u.items[0] == 1);
    CHECK(u.items[1] == 2);
    CHECK(u.items[2] == 3);
    CHECK(u.items[3] == 10);
    CHECK(t.total() == 6); // oryginalna taca się nie zmienia
}

TEST_CASE("addToTray dla std::string", "[zad3][1pkt]")
{
    const Tray< std::string, 1 > t{"kawa"};
    const std::string            extra = "+ciastko";
    const auto                   u     = addToTray(t, extra);
    CHECK(std::is_same_v< std::remove_const_t< decltype(u) >, Tray< std::string, 2 > >);
    CHECK(u.total() == "kawa+ciastko");
}
