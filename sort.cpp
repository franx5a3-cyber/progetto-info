#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include "/home/frani/progetti/progetto-info/randomarray.hpp"
using namespace std;
using namespace chrono;


bool verificaOrdinamento1(const vector<int>& A){ // Theta(n)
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

//Quicksort

int Distribuzione(vector<int>& A, int sx, int px, int dx) {
    if (px != dx)
        swap(A[px], A[dx]);
    int i = sx;
    int j = dx - 1;
    while (i <= j) {
        while (i <= j && A[i] <= A[dx])
            i++;
        while (i <= j && A[j] >= A[dx])
            j--;
        if (i < j)
            swap(A[i], A[j]);
    }
    if (i != dx)
        swap(A[i], A[dx]);
    return i;
}

void QuickSortDeterministico(vector<int>& A, int sx, int dx) {
    if (sx < dx) {
        int pivot = dx; 
        // cout << "---> sx = " << sx << " dx = " << dx << endl;
        // cout << "prima: ";
        // stampaArray(A, sx, dx);
        int rango = Distribuzione(A, sx, pivot, dx);
        // cout << "dopo: ";
        // stampaArray(A, sx, dx);
        QuickSortDeterministico(A, sx, rango - 1); // magia dell'induzione/ricorsione
        QuickSortDeterministico(A, rango + 1, dx);
    }
}

void QuickSortDeterministico(vector<int>& A) { // wrapper
    QuickSortDeterministico(A, 0, A.size()-1);
}


void QuickSortRandom(vector<int>& A, int sx, int dx) {
    if (sx < dx) {
        int pivot = random(sx, dx); 
        // cout << "---> sx = " << sx << " dx = " << dx << "valore pivot = " << A[pivot] << endl;
        // cout << "prima: ";
        // stampaArray(A, sx, dx);
        int rango = Distribuzione(A, sx, pivot, dx);
        // cout << "dopo: ";
        // stampaArray(A, sx, dx);
        QuickSortRandom(A, sx, rango - 1); // magia dell'induzione/ricorsione
        QuickSortRandom(A, rango + 1, dx);
    }
}

void QuickSortRandom(vector<int>& A) { // wrapper
    QuickSortRandom(A, 0, A.size()-1);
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
    vector<int> C=A;
    vector<int> D=A;
    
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

    auto start3 = high_resolution_clock::now();
    QuickSortDeterministico(C);
    auto end3 = high_resolution_clock::now();
    auto durata3 = duration_cast<milliseconds>(end3 - start3);
    cout << "Tempo quick sort deterministico: " << durata3.count() << " millisecondi" << endl;

    auto start4 = high_resolution_clock::now();
    QuickSortRandom(D);
    auto end4 = high_resolution_clock::now();
    auto durata4 = duration_cast<milliseconds>(end4 - start4);
    cout << "Tempo quick sort random: " << durata4.count() << " millisecondi" << endl;
}