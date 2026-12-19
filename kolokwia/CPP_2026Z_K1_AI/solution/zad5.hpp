#pragma once
#include <algorithm>
#include <functional>
#include <vector>

// Zadanie 5: prepareMenu

int prepareMenu(std::vector<int>& prices, int limit)
{
    auto drogi = [limit](int cena) { return cena > limit; };
    auto znaleziony = std::find_if(prices.begin(), prices.end(), drogi);
    std::sort(prices.begin(), znaleziony, std::greater<>());
    return std::count_if(prices.begin(), prices.end(), drogi);
}
