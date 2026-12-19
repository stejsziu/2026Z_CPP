#include "zad2.hpp"
#include "catch.hpp"

#include <numbers>
#include <stdexcept>
#include <type_traits>

TEST_CASE("Figura jest abstrakcyjna", "[zad2][1pkt]")
{
    CHECK(std::is_abstract_v< Figura >);
}

TEST_CASE("Dziedziczenie i nadpisanie pole", "[zad2][1pkt]")
{
    CHECK(std::is_convertible_v< Kwadrat*, Figura* >);
    CHECK(std::is_convertible_v< Kolo*, Figura* >);
    CHECK_FALSE(std::is_abstract_v< Kwadrat >); // pamiętaj o const
    CHECK_FALSE(std::is_abstract_v< Kolo >);
}

TEST_CASE("Pole kwadratu", "[zad2][1pkt]")
{
    const Kwadrat k{3.};
    const Figura& f = k;
    CHECK(f.pole() == Approx(9.));
    CHECK(Kwadrat{0.5}.pole() == Approx(0.25));
}

TEST_CASE("Pole kola", "[zad2][1pkt]")
{
    const Kolo    o{2.};
    const Figura& f = o;
    CHECK(f.pole() == Approx(4. * std::numbers::pi));
}

TEST_CASE("poleKwadratu dla kwadratu", "[zad2][1pkt]")
{
    Kwadrat k{4.};
    CHECK(poleKwadratu(&k) == Approx(16.));
}

TEST_CASE("poleKwadratu dla kola rzuca", "[zad2][1pkt]")
{
    Kolo o{1.};
    CHECK_THROWS_AS(poleKwadratu(&o), std::logic_error);
}

TEST_CASE("poleKwadratu dla nullptr rzuca", "[zad2][1pkt]")
{
    CHECK_THROWS_AS(poleKwadratu(nullptr), std::logic_error);
}
