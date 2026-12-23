#ifndef SORTEDARRAY_H
#define SORTEDARRAY_H
#include "citizen.h"

class SortedArray {
    Citizen* arr;
    int count;
    int capacity;
public:
    SortedArray() {
        capacity = 100000;
        arr = new Citizen[capacity];
        count = 0;
    }

    void insert(Citizen c) {
        int i = count - 1;
        while (i >= 0 && arr[i].cnic > c.cnic) {
            arr[i+1] = arr[i];
            i--;
        }
        arr[i+1] = c;
        count++;
    }

    bool search(string cnic) {
        int left = 0, right = count - 1;
        while (left <= right) {
            int mid = (left + right) / 2;
            if (arr[mid].cnic == cnic) return true;
            else if (arr[mid].cnic < cnic) left = mid + 1;
            else right = mid - 1;
        }
        return false;
    }

    int size() { return count; }
};
#endif
