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

#endif