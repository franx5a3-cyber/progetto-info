#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include "/home/frani/progetti/progetto-info/randomarray.hpp"
using namespace std;
using namespace chrono;


bool verificaOrdinamento(const vector<int>& A){ // Theta(n)
    bool risultato = true; // elemento neutro rispetto all'and logico &&
    for (auto i = 0; i + 1 < A.size(); ++i){
        risultato = risultato && A[i] <= A[i+1];
    }
    return risultato;    
}

bool verificaOrdinamento2(const vector<int>& A){ // O(n)
    for (auto i = 0; i + 1 < A.size(); ++i){
        if (A[i] > A[i+1]) return false;
    }
    return true;    
}

bool verificaOrdinamento3(const vector<int>& A){ // O(n)
    auto i = 0; 
    while (i + 1 < A.size() && A[i] <= A[i+1]) ++i;
    return i + 1 >= A.size();    
}

void selectionSort(vector<int>& A){
    for (auto i = 0; i < A.size()-1; ++i){
        // cerca il minimo in A[i.. n-1] dove n = A.size()
        auto minimo = A[i];
        auto indiceMinimo = i;
        for (auto j = i + 1; j < A.size(); ++j){
            if (minimo > A[j]){
                minimo = A[j];
                indiceMinimo = j;
            }
        }
        // scambia A[i] con minimo = A[indiceMinimo], va fatto nell'ordine giusto
        A[indiceMinimo] = A[i];
        A[i] = minimo;
    }
}


void insertionSort(vector<int>& A){
    for (auto i = 1; i < A.size(); ++i){
        auto t = A[i];
        auto j = i;
        while (j > 0 && A[j-1] > t){
            A[j] = A[j-1];
            --j;
        }
        A[j] = t;
    }
}


int main(){
    auto mediaS = 0;
    auto mediaI = 0;

    //for (int i = 2; i < 2002; i++){
    int n = 40000;
    int a = -100;
    int b = 100;

    vector<int> A=generaArray(n, a, b);
    vector<int> B=A;
    
    auto start2 = high_resolution_clock::now();
    selectionSort(A);
    auto end2 = high_resolution_clock::now();
    auto durata2 = duration_cast<milliseconds>(end2 - start2);
    cout << "Tempo selection sort: " << durata2.count() << " millisecondi" << endl;

    auto start1 = high_resolution_clock::now();
    insertionSort(B);
    auto end1 = high_resolution_clock::now();
    auto durata1 = duration_cast<milliseconds>(end1 - start1);
    cout << "Tempo insertionSort: " << durata1.count() << " millisecondi" << endl;

    //mediaS += durata2.count();
    //mediaI += durata1.count();
    //}
    //cout << "Media selection sort: " << mediaS/2000.0 << " nanosecondi" << endl;
    //cout << "Media insertion sort: " << mediaI/2000.0 << " nanosecondi" << endl;
}