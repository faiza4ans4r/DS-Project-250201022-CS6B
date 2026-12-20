#include <iostream>
#include <string>
#include <chrono>
#include "../src/citizen.h"
#include "../src/linkedlist.h"
#include "../src/sortedarray.h"
#include "../src/bst.h"

using namespace std;
using namespace std::chrono;

int main() {
    int choice;
    cout << "1. Manual Entry" << endl;
    cout << "2. Auto Benchmark (10k, 25k, 50k, 100k)" << endl;
    cout << "Enter your choice 1 or 2: ";
    cin >> choice;

    // ============ MANUAL MODE ============
    if (choice == 1) {
        LinkedList ll;
        SortedArray sa;
        BST bst;
        int N;
        cout << "How many Citizens to add? ";
        cin >> N;
        for (int i = 0; i < N; i++) {
            Citizen c;
            cout << "Enter CNIC for Citizen " << i + 1 << ": ";
            cin >> c.cnic;
            cout << "Enter Name: ";
            cin >> c.name;
            cout << "Enter City: ";
            cin >> c.city;
            cout << "Enter Age: ";
            cin >> c.age;
            cout << "Enter Gender: ";
            cin >> c.gender;
            ll.insert(c);
            sa.insert(c);
            bst.insert(c);
            cout << "Citizen " << c.name << " added!" << endl;
        }
        string searchCNIC;
        cout << "\nWhich CNIC to search? ";
        cin >> searchCNIC;
        cout << "Linked List: " << (ll.search(searchCNIC) ? "Found" : "Not Found") << endl;
        cout << "Sorted Array: " << (sa.search(searchCNIC) ? "Found" : "Not Found") << endl;
        cout << "BST: " << (bst.search(searchCNIC) ? "Found" : "Not Found") << endl;
        return 0;
    }

    // ============ AUTO BENCHMARK MODE ============
    int sizes[4] = {10000, 25000, 50000, 100000};
    int cnicList[100000];

    cout << "\nN, Structure, Insert_ms, Search_10000_times_ms" << endl;

    for (int s = 0; s < 4; s++) {
        int N = sizes[s];
        cout << "\n--- Testing N = " << N << " ---" << endl;

        // 1. Create CNIC list - Simple Array, No Vector
        for (int i = 0; i < N; i++) {
            cnicList[i] = 10000 + i;
        }
        // 2. SHUFFLE - Manual Shuffle, No rand(), No Extra Library
        long long seed = 12345;
        for (int i = N - 1; i > 0; i--) {
            seed = seed * 1103515245 + 12345;
            int j = (int)(seed % (i + 1));
            if (j < 0) j = -j;
            int temp = cnicList[i];
            cnicList[i] = cnicList[j];
            cnicList[j] = temp;
        }

        string searchCNIC = to_string(cnicList[N / 2]);

        // --- LINKED LIST ---
        {
            LinkedList ll;
            auto start = high_resolution_clock::now();
            for (int i = 0; i < N; i++) {
                Citizen c;
                c.cnic = to_string(cnicList[i]);
                c.name = "Citizen" + to_string(i);
                c.city = "Islamabad";
                c.age = 20 + (i % 50);
                c.gender = (i % 2 == 0) ? "Female" : "Male";
                ll.insert(c);
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();

            // Search 10000 times - 1 search is too fast, shows 0 ms
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) {
                ll.search(searchCNIC);
            }
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();

            cout << "Linked List - Insert: " << insertMs << " ms, Search (10000 times): " << searchMs << " ms" << endl;
            cout << N << ", LinkedList, " << insertMs << ", " << searchMs << endl;
        }

        // --- SORTED ARRAY ---
        // Sorted Array Insert is O(N) per insert, so total O(N^2)
        // For 50k and 100k it takes too long, so we skip it
        if (N > 25000) {
            cout << "Sorted Array - Skipped for N = " << N << " (Too Slow, O(N^2))" << endl;
            cout << N << ", SortedArray, Skipped, Skipped" << endl;
        } else {
            SortedArray sa;
            auto start = high_resolution_clock::now();
            for (int i = 0; i < N; i++) {
                Citizen c;
                c.cnic = to_string(cnicList[i]);
                c.name = "Citizen" + to_string(i);
                c.city = "Islamabad";
                c.age = 20 + (i % 50);
                c.gender = (i % 2 == 0) ? "Female" : "Male";
                sa.insert(c);
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();

            // Search 10000 times
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) {
                sa.search(searchCNIC);
            }
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();

            cout << "Sorted Array - Insert: " << insertMs << " ms, Search (10000 times): " << searchMs << " ms" << endl;
            cout << N << ", SortedArray, " << insertMs << ", " << searchMs << endl;
        }

        // --- BST ---
        {
            BST bst;
            auto start = high_resolution_clock::now();
            for (int i = 0; i < N; i++) {
                Citizen c;
                c.cnic = to_string(cnicList[i]);
                c.name = "Citizen" + to_string(i);
                c.city = "Islamabad";
                c.age = 20 + (i % 50);
                c.gender = (i % 2 == 0) ? "Female" : "Male";
                bst.insert(c);
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();

            // Search 10000 times
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) {
                bst.search(searchCNIC);
            }
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();

            cout << "BST - Insert: " << insertMs << " ms, Search (10000 times): " << searchMs << " ms" << endl;
            cout << N << ", BST, " << insertMs << ", " << searchMs << endl;
        }
    }

    cout << "\nBenchmark Complete!" << endl;
    cout << "For INSERT: Linked List is FASTEST - O(1)" << endl;
    cout << "For SEARCH: BST and Sorted Array are FASTEST - O(log N)" << endl;
    return 0;
}
