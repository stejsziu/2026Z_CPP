#include "zad2.hpp"
#include "AllocCounter.hpp"
#include "catch.hpp"

#include <stdexcept>
#include <type_traits>

TEST_CASE("Hierarchia klas", "[zad2][1pkt]")
{
    CHECK(std::is_abstract_v< Drink >);
    CHECK(std::is_convertible_v< Espresso*, Drink* >);
    CHECK(std::is_convertible_v< Tea*, Drink* >);
}

TEST_CASE("caffeine nadpisane", "[zad2][1pkt]")
{
    // pamiętaj o const
    CHECK_FALSE(std::is_abstract_v< Espresso >);
    CHECK_FALSE(std::is_abstract_v< Tea >);
}

TEST_CASE("Wirtualny destruktor", "[zad2][1pkt]")
{
    CHECK(std::has_virtual_destructor_v< Drink >);
}

TEST_CASE("Espresso - kofeina", "[zad2][1pkt]")
{
    const Espresso e{2};
    const Drink&   d = e;
    CHECK(d.caffeine() == Approx(126.0));
}

TEST_CASE("Tea - kofeina", "[zad2][1pkt]")
{
    const Tea    t{3.0};
    const Drink& d = t;
    CHECK(d.caffeine() == Approx(24.0));
}

TEST_CASE("drinkEspresso zwraca wynik i zwalnia", "[zad2][1pkt]")
{
    const long   before = live_allocations;
    Drink*       d      = new Espresso{3};
    const double result = drinkEspresso(d);
    const long   after  = live_allocations;
    CHECK(result == Approx(189.0));
    CHECK(after == before); // obiekt powinien zostać zwolniony
}

TEST_CASE("drinkEspresso rzuca dla herbaty i nie zwalnia", "[zad2][1pkt]")
{
    const long before = live_allocations;
    Drink*     d      = new Tea{2.5};
    bool       thrown = false;
    try
    {
        drinkEspresso(d);
    }
    catch (const std::logic_error&)
    {
        thrown = true;
    }
    const long after = live_allocations;
    CHECK(thrown);
    REQUIRE(after == before + 1); // obiekt musi wciąż żyć
    CHECK(d->caffeine() == Approx(20.0));
    delete d;
}
