#pragma once
#include <algorithm>
#include <string>
#include <functional>

// Zadanie 5: sortSubstrs

void sortSubstrs(std::string& stog, const std::string& igla){

    std::string::iterator new_it, found_it;

    found_it = std::search(stog.begin(), stog.end(), igla.begin(), igla.end());

    while(found_it != stog.end()) {
        std::sort(found_it, found_it+igla.length(), std::greater<>());
        new_it = found_it + igla.size();
        found_it = std::search(new_it, stog.end(), igla.begin(), igla.end());
    }
}
