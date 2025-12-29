#pragma once

template <typename T>
class List {
public:
    virtual ~List() {}
    virtual void add(const T& item) = 0;
    virtual void addAt(int index, const T& item) = 0;
    virtual void removeAt(int index) = 0;
    virtual T& get(int index) = 0;
    virtual const T& get(int index) const = 0;
    virtual int size() const = 0;
    virtual bool isEmpty() const = 0;
    virtual void clear() = 0;
};