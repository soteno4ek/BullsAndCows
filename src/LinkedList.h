#pragma once
#include "Attempt.h"

struct Node {
    Attempt data;
    Node* next;
    Node(Attempt att);
};

class LinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    LinkedList();
    ~LinkedList();
    void add(Attempt att);
    void print() const;
    void clear();
    int getSize() const;
    bool isEmpty() const;
};