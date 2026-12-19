#include "zad1.hpp"
#include "catch.hpp"

#include <cmath>
#include <concepts>
#include <numbers>
#include <type_traits>

// "mnożyć skalarnie" = iloczyn skalarny: Point2D * Point2D -> double
template < class P >
concept AddConst = requires(const P& a, const P& b) {
    { a + b } -> std::same_as< P >;
};
template < class P >
concept DotConst = requires(const P& a, const P& b) {
    { a * b } -> std::convertible_to< double >;
};

TEST_CASE("Publiczne pola x i y typu double", "[zad1][1pkt]")
{
    Point2D p{1.5, -2.5};
    CHECK(p.x == 1.5);
    CHECK(p.y == -2.5);
    CHECK(std::is_same_v< decltype(p.x), double >);
    CHECK(std::is_same_v< decltype(p.y), double >);
}

TEST_CASE("fromPolar", "[zad1][2pkt]")
{
    const Point2D a = Point2D::fromPolar(1., 0.);
    CHECK(a.x == Approx(1.).margin(1e-9));
    CHECK(a.y == Approx(0.).margin(1e-9));
    const Point2D b = Point2D::fromPolar(2., std::numbers::pi / 2);
    CHECK(b.x == Approx(0.).margin(1e-9));
    CHECK(b.y == Approx(2.).margin(1e-9));
    const Point2D p = Point2D::fromPolar(std::sqrt(2.), std::numbers::pi / 4);
    CHECK(p.x == Approx(1.).margin(1e-9));
    CHECK(p.y == Approx(1.).margin(1e-9));
    const Point2D q = Point2D::fromPolar(3., std::numbers::pi);
    CHECK(q.x == Approx(-3.).margin(1e-9));
    CHECK(q.y == Approx(0.).margin(1e-9));
}

TEST_CASE("Dodawanie punktow", "[zad1][1pkt]")
{
    REQUIRE(AddConst< Point2D >); // Point2D operator+(const Point2D&, const Point2D&)
    if constexpr (AddConst< Point2D >)
    {
        const Point2D a{1., 2.}, b{3., -4.};
        const Point2D c = a + b;
        CHECK(c.x == Approx(4.));
        CHECK(c.y == Approx(-2.));
    }
}

TEST_CASE("Iloczyn skalarny", "[zad1][1pkt]")
{
    REQUIRE(DotConst< Point2D >); // double operator*(const Point2D&, const Point2D&)
    if constexpr (DotConst< Point2D >)
    {
        CHECK(Point2D{1., 2.} * Point2D{3., 4.} == Approx(11.));
        CHECK(Point2D{1., 0.} * Point2D{0., 1.} == Approx(0.));
        CHECK(Point2D{-2., 3.} * Point2D{4., 5.} == Approx(7.));
    }
}
