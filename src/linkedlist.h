#ifndef LINKED_LIST_H
#define LINKED_LIST_H
#include "citizen.h"

struct LLNode {
    Citizen data;
    LLNode* next;
    LLNode(Citizen c) {
        data = c;
        next = nullptr;
    }
};

class LinkedList {
    LLNode* head;
public:
    LinkedList() {
        head = nullptr;
    }

    void insert(Citizen c) {
        LLNode* n = new LLNode(c);
        n->next = head;
        head = n;
    }

    bool search(string cnic) {
        LLNode* temp = head;
        while (temp != nullptr) {
            if (temp->data.cnic == cnic)
                return true;
            temp = temp->next;
        }
        return false;
    }
};
#endif
