#include "zad2.hpp"
#include "AllocCounter.hpp"
#include "catch.hpp"

#include <type_traits>

TEST_CASE("Dziedziczenie publiczne", "[zad2][1pkt]")
{
    CHECK(std::is_base_of_v< StyleBase, Impressionism >);
    CHECK(std::is_base_of_v< StyleBase, Surrealism >);
    CHECK(std::is_convertible_v< Impressionism*, StyleBase* >);
    CHECK(std::is_convertible_v< Surrealism*, StyleBase* >);
}

TEST_CASE("computePopularity nadpisane", "[zad2][1pkt]")
{
    // pamiętaj, że const jest częścią sygnatury
    CHECK_FALSE(std::is_abstract_v< Impressionism >);
    CHECK_FALSE(std::is_abstract_v< Surrealism >);
}

TEST_CASE("Impressionism - suma pol", "[zad2][1pkt]")
{
    const Impressionism i{1870, 5};
    const StyleBase&    s = i;
    CHECK(s.computePopularity() == 1875);
}

TEST_CASE("Surrealism - iloczyn pol", "[zad2][1pkt]")
{
    const Surrealism su{1924, 3};
    const StyleBase& s = su;
    CHECK(s.computePopularity() == 5772);
}

TEST_CASE("getPopDeallocSurreal zwalnia Surrealism", "[zad2][2pkt]")
{
    const long before = live_allocations;
    StyleBase* s      = new Surrealism{20, 7};
    const int  result = getPopDeallocSurreal(s);
    const long after  = live_allocations;
    CHECK(result == 140);
    CHECK(after == before); // obiekt powinien zostać zwolniony
}

TEST_CASE("getPopDeallocSurreal nie zwalnia Impressionism", "[zad2][1pkt]")
{
    const long before = live_allocations;
    StyleBase* s      = new Impressionism{20, 7};
    const int  result = getPopDeallocSurreal(s);
    const long after  = live_allocations;
    CHECK(result == 27);
    REQUIRE(after == before + 1); // obiekt musi wciąż żyć
    CHECK(s->computePopularity() == 27);
    delete s;
}
