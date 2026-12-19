#pragma once
#include <list>
#include <algorithm>

// Zadanie 4: filterTriangles

// --- Dane (z treści zadania) ---
struct Triangle {
    double a, b, c;
};


// --------------------------------

auto filterTriangles(const std::list<Triangle>& oryginal) {
    std::list<Triangle> nowa_lista;
    std::for_each(oryginal.rbegin(), oryginal.rend(), [&](const Triangle& macacz_trojkatow) {
        double a = macacz_trojkatow.a, b = macacz_trojkatow.b, c = macacz_trojkatow.c;

        if( std::max({a, b, c}) < a + b + c - std::max({a, b, c}))
            nowa_lista.emplace_back(macacz_trojkatow);
    });

    return nowa_lista;
}
