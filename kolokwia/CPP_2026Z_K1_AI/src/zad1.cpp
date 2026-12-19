#include "zad1.hpp"
#include "catch.hpp"

#include <concepts>
#include <string>

template < class T >
concept PublicName = requires(T t) { t.name_; };
template < class T >
concept PublicShots = requires(T t) { t.shots_; };
template < class T >
concept PublicPrice = requires(T t) { t.price_; };
template < class T >
concept PublicCount = requires { T::num_coffees; };
template < class T >
concept GettersConst = requires(const T& c) {
    { c.getName() } -> std::convertible_to< std::string >;
    { c.getShots() } -> std::convertible_to< int >;
    { c.getPrice() } -> std::convertible_to< double >;
};
template < class T >
concept PlusOnConst = requires(const T& c) {
    { c + 2 } -> std::same_as< T >;
};
template < class T >
concept MemberPlus = requires(const T& c) { c.operator+(2); };

TEST_CASE("Konstruktor i gettery", "[zad1][1pkt]")
{
    const Coffee c{"Latte", 1, 12.0};
    CHECK(c.getName() == "Latte");
    CHECK(c.getShots() == 1);
    CHECK(c.getPrice() == Approx(12.0));
}

TEST_CASE("Licznik kaw", "[zad1][1pkt]")
{
    const int before = Coffee::numCoffees();
    Coffee    a{"A", 1, 1.0};
    CHECK(Coffee::numCoffees() == before + 1);
    Coffee b{"B", 2, 2.0};
    Coffee c = b + 1; // operator + tworzy nowy obiekt konstruktorem
    CHECK(Coffee::numCoffees() == before + 3);
}

TEST_CASE("Operator +", "[zad1][1pkt]")
{
    const Coffee c{"Latte", 1, 12.0};
    const Coffee d = c + 2;
    CHECK(d.getName() == "Latte");
    CHECK(d.getShots() == 3);
    CHECK(d.getPrice() == Approx(17.0));
}

TEST_CASE("Operator + nie zmienia oryginalu", "[zad1][1pkt]")
{
    Coffee       c{"Americano", 2, 9.5};
    const Coffee d = c + 1;
    CHECK(c.getShots() == 2);
    CHECK(c.getPrice() == Approx(9.5));
    CHECK(d.getShots() == 3);
    CHECK(d.getPrice() == Approx(12.0));
}

TEST_CASE("Pola prywatne", "[zad1][1pkt]")
{
    CHECK_FALSE(PublicName< Coffee >);
    CHECK_FALSE(PublicShots< Coffee >);
    CHECK_FALSE(PublicPrice< Coffee >);
    CHECK_FALSE(PublicCount< Coffee >);
}

TEST_CASE("Const i operator poza klasa", "[zad1][1pkt]")
{
    CHECK(GettersConst< Coffee >);     // gettery jako metody const
    CHECK(PlusOnConst< Coffee >);      // Coffee operator+(const Coffee&, int)
    CHECK_FALSE(MemberPlus< Coffee >); // zdefiniowany poza klasą
}
