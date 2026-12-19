#include "zad5.hpp"
#include "catch.hpp"

#include <vector>

// Pola w kolejności: x1, x2, y1, y2. Długość = hypot(x2 - x1, y2 - y1).
// x1 służy jako "etykieta" odcinka.
static Segment seg(double label, double length)
{
    return Segment{label, label + length, 0., 0.};
}

static bool labels(const std::vector< Segment >& v, const std::vector< double >& want)
{
    if (v.size() != want.size())
        return false;
    for (std::size_t i = 0; i < want.size(); ++i)
        if (v[i].x1 != want[i])
            return false;
    return true;
}

TEST_CASE("Przyklad ABCDEF", "[zad5][2pkt]")
{
    std::vector< Segment > v{seg(1, 5), seg(2, 3), seg(3, 2), seg(4, 1.5), seg(5, 0.5), seg(6, 4)};
    rotate(v);
    CHECK(labels(v, {5, 6, 1, 2, 3, 4}));
}

TEST_CASE("Tylko pierwszy krotki sie liczy", "[zad5][1pkt]")
{
    std::vector< Segment > v{seg(1, 5), seg(2, 0.1), seg(3, 0.2)};
    rotate(v);
    CHECK(labels(v, {2, 3, 1}));
}

TEST_CASE("Krotki na poczatku", "[zad5][1pkt]")
{
    std::vector< Segment > v{seg(1, 0.1), seg(2, 5), seg(3, 6)};
    rotate(v);
    CHECK(labels(v, {1, 2, 3}));
}

TEST_CASE("Brak krotkich", "[zad5][1pkt]")
{
    std::vector< Segment > v{seg(1, 5), seg(2, 3), seg(3, 2)};
    rotate(v);
    CHECK(labels(v, {1, 2, 3}));
    std::vector< Segment > empty;
    rotate(empty);
    CHECK(empty.empty());
}

TEST_CASE("Dlugosc 1.0 nie jest krotsza", "[zad5][1pkt]")
{
    std::vector< Segment > v{seg(1, 5), seg(2, 1.0), seg(3, 0.99)};
    rotate(v);
    CHECK(labels(v, {3, 1, 2}));
}

TEST_CASE("Kolejnosc pol i dlugosc euklidesowa", "[zad5][1pkt]")
{
    // x1=0, x2=0.5, y1=10, y2=10 -> długość 0.5 (przy złej kolejności pól wyszłoby ~14)
    std::vector< Segment > v{seg(1, 5), Segment{0., 0.5, 10., 10.}, seg(3, 5)};
    rotate(v);
    CHECK(v[0].x2 == 0.5);
    CHECK(v[0].y1 == 10.);
    // dx = dy = 0.8 -> ~1.13 (nie krótki); dx = dy = 0.6 -> ~0.85 (krótki)
    std::vector< Segment > w{Segment{1., 1.8, 0., 0.8}, Segment{2., 2.6, 0., 0.6}};
    rotate(w);
    CHECK(w[0].x1 == 2.);
}
