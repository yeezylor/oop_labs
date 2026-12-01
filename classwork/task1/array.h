#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <stdexcept>
#include <limits>

class CountedObject {
    inline static int next_counter = 0;
    const int counter;
public:
    CountedObject() : counter(++next_counter) {}
    CountedObject(const CountedObject&) : CountedObject() {}
    CountedObject& operator=(const CountedObject&) { return *this; }
    int get_counter() const { return counter; }
};

template<typename T>
class Container {
public:
    virtual ~Container() = default;
    virtual std::size_t size() const = 0;
    virtual void add(T value) = 0;
};

template<typename T>
class Array : public Container<T>, virtual public CountedObject {
    T* data_ = nullptr;
    std::size_t size_ = 0;
public:
    Array() = default;
    Array(const Array& arr);
    ~Array() override;
    std::size_t size() const override;
    Array& operator=(const Array& arr);
    T& operator[](std::size_t index);
    const T& operator[](std::size_t index) const;
    bool operator==(const Array& other) const;
    bool operator!=(const Array& other) const;
    void clear();
    virtual void put(std::size_t index, T value);
    T get(std::size_t index) const;
    void add(T value) override;
    T* begin();
    T* end();
};

template<typename T>
bool operator==(const Array<T>& a, const Array<T>& b) {
    return a.operator==(b);
}
template<typename T>
bool operator!=(const Array<T>& a, const Array<T>& b) {
    return a.operator!=(b);
}

template<typename T>
class List : public Container<T>, virtual public CountedObject {
    struct Node {
        T data;
        Node* next;
    };
    Node* head = nullptr;
    std::size_t size_ = 0;
public:
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;
    ~List() override;
    void add(T value) override;
    std::size_t size() const override;
    class Iterator {
        Node* current_;
    public:
        Iterator(Node* node);
        T& operator*() const;
        Iterator& operator++();
        bool operator!=(const Iterator& other) const;
    };
    Iterator begin();
    Iterator end();
};

template<typename T>
class Chimera : public Array<T>, public List<T> {
public:
    void put(std::size_t index, T value) override {
        Array<T>::put(index, value);
        List<T>::add(value);
    }
    void add(T value) override {
        put(Array<T>::size(), value);
    }
    std::size_t size() const override {
        return Array<T>::size();
    }
};

template<typename T>
std::unique_ptr<Container<T>> create(const std::string& name);

