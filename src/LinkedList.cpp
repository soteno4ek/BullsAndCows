#include "LinkedList.h"
#include <iostream>

Node::Node(Attempt att) : data(att), next(nullptr) {}

LinkedList::LinkedList() : head(nullptr), tail(nullptr), size(0) {}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::add(Attempt att) {
    Node* newNode = new Node(att);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    size++;
}

void LinkedList::print() const {
    Node* current = head;
    int num = 1;
    while (current != nullptr) {
        std::cout << num++ << ". " << current->data.guess
                  << " | Быки: " << current->data.bulls
                  << " | Коровы: " << current->data.cows << std::endl;
        current = current->next;
    }
}

void LinkedList::clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

int LinkedList::getSize() const {
    return size;
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}