#pragma once

#include "Human.hpp"

#include <list>
#include <vector>
#include <print>
#include <algorithm>
#include <numeric>

/*
cmake -S . -B build && cmake --build build && ./build/zal
*/

std::vector< char >   foo(std::list< Human >& kolejkaLudzi) { // zwraca tablicę czarów
    std::vector < char > lubiZwierzeCzy;

    std::for_each(kolejkaLudzi.begin(), kolejkaLudzi.end(), [](Human& podroznik) { podroznik.birthday(); });
    std::for_each(kolejkaLudzi.rbegin(), kolejkaLudzi.rend(), [&](const Human& podroznik) { if(podroznik.isMonster()) lubiZwierzeCzy.emplace_back('n'); else  lubiZwierzeCzy.emplace_back('y'); } );
    return lubiZwierzeCzy;
}
