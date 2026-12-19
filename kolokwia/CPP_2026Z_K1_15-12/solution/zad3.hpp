#pragma once

// Zadanie 3: szablon VectorN<N> + szablon funkcji projectOntoCartPlane<M>

template<unsigned int N>
struct VectorN
{
      double coefs[N];
};

template<unsigned int M>
VectorN<M-1> projectOntoCartPlane(const VectorN<M>& wektorek, unsigned int i) {
    VectorN<M-1> nowy_wektorek;
    unsigned int k = 0;
    for(unsigned int j = 0; j < M ; j++){
        if(j == i)
            continue;
        else{
            nowy_wektorek.coefs[k] = wektorek.coefs[j];
            k++;
        }
    }

    return nowy_wektorek;
}
