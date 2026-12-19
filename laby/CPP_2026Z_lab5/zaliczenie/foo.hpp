#pragma once

#include "Human.hpp"

#include <list>
#include <vector>

/*
cmake -S . -B build && cmake --build build && ./build/zal
*/
std::vector< char >   foo(std::list< Human >& kolejkaLudzi) { // zwraca tablicę czarów
    std::vector < char > lubiZwierzeCzy;

    for(auto podroznik = kolejkaLudzi.rbegin(); podroznik != kolejkaLudzi.rend(); ++podroznik){
        podroznik->birthday();
        if(podroznik->isMonster())
            lubiZwierzeCzy.emplace_back('n');
        else
            lubiZwierzeCzy.emplace_back('y');
    }

    return lubiZwierzeCzy;
}
