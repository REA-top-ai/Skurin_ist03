#pragma once

// The default object owns the chain. Data nodes share its endpoints.
class List {
private:
    List* owner = this;
    int count = 0;
    List* first = nullptr;
    List* last = nullptr;
    List(List* owner, int value);
public:
    List*& head = first;
    List*& tail = last;
    List* next = nullptr;
    List* previous = nullptr;
    int value = 0;

    List() = default;
    explicit List(const char* filename);
    ~List();
    List(const List&) = delete;
    List& operator=(const List&) = delete;
    void add(int value);
    void remove(List* element);
    int size() const;
    void serialize(const char* filename) const;
};
