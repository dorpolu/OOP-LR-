#pragma once
#include "List.h"
#include <stdexcept>
#include <utility>

template <typename T>
class ArrayList : public List<T> {
private:
    T* data;
    int capacity;
    int listSize;

    void resize(int newCapacity) {
        T* newData = new T[newCapacity];

        for (int i = 0; i < listSize; i++) {
            newData[i] = std::move(data[i]);
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    ArrayList() : data(new T[10]), capacity(10), listSize(0) {}

    ArrayList(int initialCapacity) : data(new T[initialCapacity]),
        capacity(initialCapacity),
        listSize(0) {}

    ~ArrayList() {
        delete[] data;
    }

    void add(const T& item) override {
        if (listSize >= capacity) {
            resize(capacity * 2);
        }

        data[listSize++] = item;
    }

    void addAt(int index, const T& item) override {
        if (index < 0 || index > listSize) {
            throw std::out_of_range("Index out of range");
        }

        if (listSize >= capacity) {
            resize(capacity * 2);
        }

        for (int i = listSize; i > index; i--) {
            data[i] = std::move(data[i - 1]);
        }

        data[index] = item;
        listSize++;
    }

    void removeAt(int index) override {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        for (int i = index; i < listSize - 1; i++) {
            data[i] = std::move(data[i + 1]);
        }

        listSize--;
    }

    T& get(int index) override {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        return data[index];
    }

    const T& get(int index) const override {
        if (index < 0 || index >= listSize) {
            throw std::out_of_range("Index out of range");
        }

        return data[index];
    }

    int size() const override {
        return listSize;
    }

    bool isEmpty() const override {
        return listSize == 0;
    }

    void clear() override {
        listSize = 0;
    }
};