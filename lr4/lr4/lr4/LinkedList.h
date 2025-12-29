#pragma once
#include "List.h"
#include <stdexcept>

template <typename T>
class LinkedList : public List<T> {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int listSize;

public:
    LinkedList() : head(nullptr), tail(nullptr), listSize(0) {}

    ~LinkedList() {
        clear();
    }

    void add(const T& item) override {
        Node* newNode = new Node(item);

        if (!head) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        listSize++;
    }

    void addAt(int index, const T& item) override {
        if (index < 0 || index > listSize) {
            throw std::out_of_range("Index out of range");
        }

        if (index == listSize) {
            add(item);
            return;
        }

        Node* newNode = new Node(item);

        if (index == 0) {
            newNode->next = head;
            if (head) head->prev = newNode;
            head = newNode;
            if (!tail) tail = newNode;
        }
        else {
            Node* current = getNode(index);
            newNode->prev = current->prev;
            newNode->next = current;
            current->prev->next = newNode;
            current->prev = newNode;
        }

        listSize++;
    }

    void removeAt(int index) override {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        Node* toDelete = getNode(index);

        if (toDelete->prev) {
            toDelete->prev->next = toDelete->next;
        }
        else {
            head = toDelete->next;
        }

        if (toDelete->next) {
            toDelete->next->prev = toDelete->prev;
        }
        else {
            tail = toDelete->prev;
        }

        delete toDelete;
        listSize--;
    }

    T& get(int index) override {
        return getNode(index)->data;
    }

    const T& get(int index) const override {
        return const_cast<LinkedList*>(this)->getNode(index)->data;
    }

    int size() const override {
        return listSize;
    }

    bool isEmpty() const override {
        return listSize == 0;
    }

    void clear() override {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        listSize = 0;
    }

private:
    Node* getNode(int index) {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }

        return current;
    }
};