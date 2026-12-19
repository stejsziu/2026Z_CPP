#include "zad3.hpp"
#include "catch.hpp"

#include <initializer_list>
#include <type_traits>

template < int N >
static VectorN< N > make(std::initializer_list< double > vals)
{
    VectorN< N > v{};
    int          i = 0;
    for (double d : vals)
        v.coefs[i++] = d;
    return v;
}

TEST_CASE("Pole coefs", "[zad3][1pkt]")
{
    VectorN< 3 > v{};
    v.coefs[0] = 1.;
    v.coefs[2] = 3.;
    CHECK(v.coefs[2] == 3.);
    CHECK(sizeof(VectorN< 5 >) == 5 * sizeof(double)); // statyczna tablica N double'i
}

TEST_CASE("Typ zwracany projekcji", "[zad3][2pkt]")
{
    const VectorN< 4 > v{};
    CHECK(std::is_same_v< decltype(projectOntoCartPlane(v, 0)), VectorN< 3 > >);
    const VectorN< 2 > w{};
    CHECK(std::is_same_v< decltype(projectOntoCartPlane(w, 0)), VectorN< 1 > >);
}

TEST_CASE("Usuniecie srodkowej wspolrzednej", "[zad3][1pkt]")
{
    const auto r = projectOntoCartPlane(make< 4 >({1., 2., 3., 4.}), 1);
    CHECK(r.coefs[0] == 1.);
    CHECK(r.coefs[1] == 3.);
    CHECK(r.coefs[2] == 4.);
}

TEST_CASE("Usuniecie pierwszej wspolrzednej", "[zad3][1pkt]")
{
    const auto r = projectOntoCartPlane(make< 3 >({7., 8., 9.}), 0);
    CHECK(r.coefs[0] == 8.);
    CHECK(r.coefs[1] == 9.);
}

TEST_CASE("Usuniecie ostatniej wspolrzednej", "[zad3][1pkt]")
{
    const auto r = projectOntoCartPlane(make< 3 >({7., 8., 9.}), 2);
    CHECK(r.coefs[0] == 7.);
    CHECK(r.coefs[1] == 8.);
}

TEST_CASE("Wymiar 2 i argument niezmieniony", "[zad3][1pkt]")
{
    const auto v = make< 2 >({5., 6.});
    CHECK(projectOntoCartPlane(v, 0).coefs[0] == 6.);
    CHECK(projectOntoCartPlane(v, 1).coefs[0] == 5.);
    CHECK(v.coefs[0] == 5.);
    CHECK(v.coefs[1] == 6.);
}
