#include "zad5.hpp"
#include "catch.hpp"

#include <string>

TEST_CASE("Przyklad z tresci", "[zad5][3pkt]")
{
    std::string haystack = "Przedmiot C++ jest moim ulubionym przedmiotem.\n"
                           "Inne przedmioty nie będą tak przydatne w mojej karierze.\n";
    const std::string needle = "przedmiot";
    sortSubstrs(haystack, needle);
    CHECK(haystack == "Przedmiot C++ jest moim ulubionym ztrpomiedem.\n"
                      "Inne ztrpomiedy nie będą tak przydatne w mojej karierze.\n");
}

TEST_CASE("Brak wystapien", "[zad5][1pkt]")
{
    std::string s = "nic tu nie ma";
    sortSubstrs(s, "xyz");
    CHECK(s == "nic tu nie ma");
}

TEST_CASE("Wystapienie na poczatku i na koncu", "[zad5][1pkt]")
{
    std::string s = "abc---abc";
    sortSubstrs(s, "abc");
    CHECK(s == "cba---cba");
}

TEST_CASE("Wystapienia obok siebie", "[zad5][1pkt]")
{
    std::string s = "abcabcabc";
    sortSubstrs(s, "abc");
    CHECK(s == "cbacbacba");
}

TEST_CASE("Caly stog i wielkosc liter", "[zad5][1pkt]")
{
    std::string s = "hello";
    sortSubstrs(s, "hello");
    CHECK(s == "ollhe");

    std::string t = "Ab ab";
    sortSubstrs(t, "ab");
    CHECK(t == "Ab ba");
}
