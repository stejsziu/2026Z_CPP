#include "zad1.hpp"
#include "catch.hpp"

#include <concepts>

// Sprawdzenia w postaci konceptów: brak danej cechy psuje tylko jeden test, a nie kompilację.
template < class T >
concept PublicTitle = requires(T t) { t.title_; };
template < class T >
concept PublicAuthor = requires(T t) { t.author_; };
template < class T >
concept PublicYear = requires(T t) { t.year_; };
template < class T >
concept PublicCount = requires { T::num_paintings; };
template < class T >
concept AndOnConst = requires(const T& p) {
    { p & "x" } -> std::convertible_to< bool >;
};

TEST_CASE("Operator & - poprawny autor", "[zad1][1pkt]")
{
    Painting p{"The Woman at the Piano", "Natan Altman", 1914};
    CHECK(p & "Natan Altman");
}

TEST_CASE("Operator & - niepoprawny autor", "[zad1][1pkt]")
{
    Painting p{"The Woman at the Piano", "Natan Altman", 1914};
    CHECK_FALSE(p & "Jan Kowalski");
    CHECK_FALSE(p & "The Woman at the Piano"); // tytuł to nie autor
    CHECK_FALSE(p & "Natan");                  // tylko pełna zgodność
}

TEST_CASE("Licznik obrazow", "[zad1][2pkt]")
{
    const int before = Painting::numPaintings();
    Painting  a{"A", "X", 1900};
    CHECK(Painting::numPaintings() == before + 1);
    Painting b{"B", "Y", 1901};
    Painting c{"C", "Z", 1902};
    CHECK(Painting::numPaintings() == before + 3);
}

TEST_CASE("Pola prywatne", "[zad1][1pkt]")
{
    CHECK_FALSE(PublicTitle< Painting >);
    CHECK_FALSE(PublicAuthor< Painting >);
    CHECK_FALSE(PublicYear< Painting >);
    CHECK_FALSE(PublicCount< Painting >);
}

TEST_CASE("Operator & na stalym obiekcie", "[zad1][1pkt]")
{
    CHECK(AndOnConst< Painting >); // operator & powinien przyjmować const Painting&
}
