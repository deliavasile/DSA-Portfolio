#ifndef HEAP_H
#define HEAP_H

#include <iostream>
using namespace std;

template<typename T>
class Heap {
public:
    T *H;
    int currentDim, maxDim;

    Heap(int maxDim) {
        this->maxDim = maxDim;
        H = new T[this->maxDim];
        currentDim = -1;
    }

    void insertElement(T x) {
        if (currentDim == maxDim - 1) {
            cout << "Error!" << endl;
            return;
        }
        currentDim++;
        H[currentDim] = x;
        filterUp(currentDim);
    }

    T peek() {
        if (currentDim == -1) {
            cout << "Error!" << endl;
            T x;
            return x;
        }
        return H[0];
    }

    T deleteElement() {
        if (currentDim == -1) {
            cout << "Error!" << endl;
            T x;
            return x;
        }

        T minValue = H[0];
        H[0] = H[currentDim];
        currentDim--;
        if (currentDim > 0)
            filterDown();

        return minValue;
    }

private:
    void filterUp(int l) {
        int parent;
        T vaux;
        parent = (l - 1) / 2;
        while (l > 0 && H[parent] > H[l]) {
            vaux = H[parent];
            H[parent] = H[l];
            H[l] = vaux;

            l = parent;
            parent = (l - 1) / 2;
        }
    }

    void filterDown() {
        int l = 0;
        T vaux;

        while (1) {
            int left = 2 * l + 1;
            int right = 2 * (l + 1);
            int smallest = l;

            if (left <= currentDim && H[left] < H[smallest])
                smallest = left;
            if (right <= currentDim && H[right] < H[smallest])
                smallest = right;

            if (smallest != l) {
                vaux = H[smallest];
                H[smallest] = H[l];
                H[l] = vaux;
                l = smallest;
            } else {
                break;
            }
        }
    }
};

#endif // HEAP_H
