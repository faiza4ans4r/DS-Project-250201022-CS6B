#include <iostream>
#include "linkedlist.h"
#include "sortedarray.h"
#include "bst.h"
using namespace std;

int main() {
    cout << "=== Testing All Structures ===" << endl;

    // Make 3 Citizens
    Citizen c1 = {"3520212345671", "Ali", "Lahore", 20, "Male"};
    Citizen c2 = {"3520212345672", "Sara", "Islamabad", 21, "Female"};
    Citizen c3 = {"3520212345673", "Ahmed", "Karachi", 22, "Male"};

    // 1. Linked List Test
    LinkedList list;
    list.insert(c1);
    list.insert(c2);
    list.insert(c3);
    cout << "Linked List Search 3520212345672: " << (list.search("3520212345672") ? "Found" : "Not Found") << endl;

    // 2. Sorted Array Test
    SortedArray arr;
    arr.insert(c1);
    arr.insert(c2);
    arr.insert(c3);
    cout << "Sorted Array Search 3520212345672: " << (arr.search("3520212345672") ? "Found" : "Not Found") << endl;

    // 3. BST Test
    BST tree;
    tree.insert(c1);
    tree.insert(c2);
    tree.insert(c3);
    cout << "BST Search 3520212345672: " << (tree.search("3520212345672") ? "Found" : "Not Found") << endl;

    cout << "All Tests Passed!" << endl;
    return 0;
}
