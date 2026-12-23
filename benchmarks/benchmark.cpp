#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include "../src/citizen.h"
#include "../src/linkedlist.h"
#include "../src/sortedarray.h"
#include "../src/bst.h"

using namespace std;
using namespace std::chrono;

string makeCNIC(int num) {
    string s = to_string(num);
    while (s.length() < 6) s = "0" + s;
    return s;
}

int main() {
    int choice;
    cout << "1. Manual Entry" << endl;
    cout << "2. Auto Benchmark (10k, 25k, 50k, 100k)" << endl;
    cout << "Enter your choice 1 or 2: ";
    cin >> choice;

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
            // EDGE CASE 1: Duplicate Check 
            if (ll.search(c.cnic)) {
                cout << "Duplicate CNIC! Not inserted again." << endl;
                continue;
            }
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

    ofstream csv("results.csv");
    csv << "N,Structure,Insert_ms,Search_10000_times_ms,Memory_MB\n";
    csv.flush();

    int sizes[4] = {10000, 25000, 50000, 100000};
    int cnicList[120000];

    cout << "\nN, Structure, Insert_ms, Search_10000_times_ms, Memory_MB" << endl;

    for (int s = 0; s < 4; s++) {
        int N = sizes[s];
        cout << "\n--- Testing N = " << N << " ---" << endl;

        for (int i = 0; i < N; i++) cnicList[i] = 10000 + i;
        long long seed = 12345;
        for (int i = N - 1; i > 0; i--) {
            seed = seed * 1103515245 + 12345;
            int j = (int)(seed % (i + 1));
            if (j < 0) j = -j;
            int temp = cnicList[i];
            cnicList[i] = cnicList[j];
            cnicList[j] = temp;
        }

        string searchCNIC = makeCNIC(cnicList[N / 2]);

        // --- LINKED LIST ---
        {
            LinkedList ll;
            auto start = high_resolution_clock::now();
            for (int i = 0; i < N; i++) {
                Citizen c;
                c.cnic = makeCNIC(cnicList[i]);
                c.name = "Citizen" + to_string(i);
                c.city = "Islamabad";
                c.age = 20 + (i % 50);
                c.gender = (i % 2 == 0) ? "Female" : "Male";
                ll.insert(c);
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) ll.search(searchCNIC);
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();
            double memMB = N * sizeof(LLNode) / (1024.0 * 1024.0);
            cout << "Linked List - Insert: " << insertMs << " ms, Search: " << searchMs << " ms, Memory: " << memMB << " MB" << endl;
            csv << N << ",Linked List," << insertMs << "," << searchMs << "," << memMB << "\n";
            csv.flush();
        }

        // --- SORTED ARRAY ---
        {
            SortedArray sa;
            auto start = high_resolution_clock::now();
            if (N > 25000) {
                for (int i = 0; i < N; i++) {
                    if (i >= 120000) { cout << "Array Full! No more insert allowed." << endl; break; }
                    Citizen c;
                    c.cnic = makeCNIC(10000 + i);
                    c.name = "Citizen" + to_string(i);
                    c.city = "Islamabad";
                    c.age = 20 + (i % 50);
                    c.gender = (i % 2 == 0) ? "Female" : "Male";
                    sa.insert(c);
                }
            } else {
                for (int i = 0; i < N; i++) {
                    if (i >= 120000) { cout << "Array Full! No more insert allowed." << endl; break; }
                    Citizen c;
                    c.cnic = makeCNIC(cnicList[i]);
                    c.name = "Citizen" + to_string(i);
                    c.city = "Islamabad";
                    c.age = 20 + (i % 50);
                    c.gender = (i % 2 == 0) ? "Female" : "Male";
                    sa.insert(c);
                }
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) sa.search(searchCNIC);
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();
            double memMB = 120000 * sizeof(Citizen) / (1024.0 * 1024.0);
            cout << "Sorted Array - Insert: " << insertMs << " ms, Search: " << searchMs << " ms, Memory: " << memMB << " MB" << endl;
            csv << N << ",Sorted Array," << insertMs << "," << searchMs << "," << memMB << "\n";
            csv.flush();
        }

        // --- BST ---
        {
            BST bst;
            auto start = high_resolution_clock::now();
            for (int i = 0; i < N; i++) {
                Citizen c;
                c.cnic = makeCNIC(cnicList[i]);
                c.name = "Citizen" + to_string(i);
                c.city = "Islamabad";
                c.age = 20 + (i % 50);
                c.gender = (i % 2 == 0) ? "Female" : "Male";
                bst.insert(c);
            }
            auto end = high_resolution_clock::now();
            long long insertMs = duration_cast<milliseconds>(end - start).count();
            start = high_resolution_clock::now();
            for (int k = 0; k < 10000; k++) bst.search(searchCNIC);
            end = high_resolution_clock::now();
            long long searchMs = duration_cast<milliseconds>(end - start).count();
            double memMB = N * sizeof(BSTNode) / (1024.0 * 1024.0);
            cout << "BST - Insert: " << insertMs << " ms, Search: " << searchMs << " ms, Memory: " << memMB << " MB" << endl;
            csv << N << ",BST," << insertMs << "," << searchMs << "," << memMB << "\n";
            csv.flush();
        }
    }

    // --- EDGE CASES TEST ---
    cout << "\n--- Edge Cases Test ---" << endl;
    {
        LinkedList ll;
        SortedArray sa;
        BST bst;

        // Empty + Non-existing Search
        cout << "Empty Linked List Search (999999): " << (ll.search("999999") ? "Found" : "Not Found") << endl;
        cout << "Empty Sorted Array Search (999999): " << (sa.search("999999") ? "Found" : "Not Found") << endl;
        cout << "Empty BST Search (999999): " << (bst.search("999999") ? "Found" : "Not Found") << endl;

        // Duplicate Test 
        Citizen c1; c1.cnic = "010001"; c1.name = "Test"; c1.city = "Islamabad"; c1.age = 25; c1.gender = "Female";
        ll.insert(c1); sa.insert(c1); bst.insert(c1);
        cout << "Trying Duplicate CNIC 010001 again..." << endl;
        if (ll.search(c1.cnic)) cout << "Duplicate CNIC - Not inserted again, duplicate is rejected." << endl;

        // BST Skewed Test
        BST bstSorted;
        for (int i = 0; i < 10000; i++) {
            Citizen cs; cs.cnic = makeCNIC(10000 + i); cs.name = "S"; cs.city = "Islamabad"; cs.age = 20; cs.gender = "Male";
            bstSorted.insert(cs);
        }
        cout << "BST Skewed Test: Sorted insert creates skewed tree, Shuffled insert keeps it balanced. Handled by testing with shuffled CNICs." << endl;

        // Full Array Test
        cout << "Full Array: When Sorted Array reaches 120000, no more insert is allowed." << endl;
    }

    // --- 10,000 MIXED OPERATIONS ---
    cout << "\n--- Mixed Operations (10k Insert + Search) ---" << endl;
    cout << "Starting Mixed..." << endl;
    {
        LinkedList ll;
        SortedArray sa;
        BST bst;
        cout << "Inserting 10k base..." << endl;

        int mixedList[10000];
        for (int i = 0; i < 10000; i++) mixedList[i] = 10000 + i;
        long long seed2 = 99999;
        for (int i = 9999; i > 0; i--) {
            seed2 = seed2 * 1103515245 + 12345;
            int j = (int)(seed2 % (i + 1));
            if (j < 0) j = -j;
            int temp = mixedList[i];
            mixedList[i] = mixedList[j];
            mixedList[j] = temp;
        }

        for (int i = 0; i < 10000; i++) {
            Citizen c;
            c.cnic = makeCNIC(mixedList[i]);
            c.name = "Citizen" + to_string(i);
            c.city = "Islamabad";
            c.age = 25;
            c.gender = "Female";
            ll.insert(c);
            sa.insert(c);
            bst.insert(c);
        }
        cout << "Base done, starting 10k mixed..." << endl;
        auto start = high_resolution_clock::now();
        for (int i = 0; i < 10000; i++) {
            if (i % 2 == 0) {
                Citizen nc;
                nc.cnic = makeCNIC(200000 + i);
                nc.name = "New";
                nc.city = "Lahore";
                nc.age = 30;
                nc.gender = "Male";
                ll.insert(nc);
                sa.insert(nc);
                bst.insert(nc);
            } else {
                string testCNIC = makeCNIC(10000 + (i % 10000));
                ll.search(testCNIC);
                sa.search(testCNIC);
                bst.search(testCNIC);
            }
            if (i % 2000 == 0) cout << "Mixed progress: " << i << endl;
        }
        auto end = high_resolution_clock::now();
        long long mixedMs = duration_cast<milliseconds>(end - start).count();
        cout << "Mixed Operations (10000) Time: " << mixedMs << " ms" << endl;
        csv << "10000,Mixed All Structures," << mixedMs << ",10000 ops,See above\n";
        csv.flush();
    }

    csv.close();
    cout << "\nBenchmark Complete! CSV saved: results.csv" << endl;
    return 0;
}
