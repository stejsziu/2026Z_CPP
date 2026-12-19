#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

// Zadanie 5: rotate

// --- Dane (z treści zadania) ---
struct Segment {
    double x1, x2, y1, y2;
};
// --------------------------------

void rotate(std::vector<Segment>& oryginal){
    std::vector<Segment>::iterator it = std::find_if(oryginal.begin(), oryginal.end(), [&](const Segment& macacz_odcinkow){
        return sqrt(  pow(macacz_odcinkow.x1 - macacz_odcinkow.x2, 2) + pow(macacz_odcinkow.y1 - macacz_odcinkow.y2, 2)  ) < 1.0; });
    std::rotate(oryginal.begin(), it, oryginal.end());
}
