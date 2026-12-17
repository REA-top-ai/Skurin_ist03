#pragma once
#include "List.h"
#include <memory>
#include <vector>

struct SearchResult {
    List* exact = nullptr;
    List* first = nullptr;
    List* second = nullptr;
};

class Index {
public:
    Index* left = nullptr;
    Index* right = nullptr;
    explicit Index(List* list);
    Index(const char* filename, List* list);
    ~Index();
    Index(const Index&) = delete;
    Index& operator=(const Index&) = delete;
    void add(List* element);
    const SearchResult* search(int value) const;
    void rebalance();
    void serialize(const char* filename) const;
private:
    std::vector<List*> elements;
    std::unique_ptr<Index> leftOwner, rightOwner;
    mutable SearchResult result;
    List* item = nullptr;
    List* source = nullptr;
    Index() = default;
    void build(const std::vector<List*>& sorted, std::size_t begin, std::size_t end);
};
