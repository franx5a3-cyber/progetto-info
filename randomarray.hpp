#ifndef randomarray_HPP
#define randomarray_HPP

#include <iostream>
#include <vector> 
#include <random>
using namespace std;

inline std::vector<int> generaArray(int n, int min, int max) {
    using namespace std;
    
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(min, max);

    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        A[i] = distrib(gen);
    }
    
    return A;
}

int random(int a, int b){ // restituisce un numero random in [a..b]
    static random_device rd;  // per inizializzare il generatore
    static mt19937 gen(rd()); // static evita di creare ogni volta il generatore a ogni chiamata 
    uniform_int_distribution<int> dist(a, b);

    return dist(gen);
}

#endif