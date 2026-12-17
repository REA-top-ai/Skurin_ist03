#include "List.h"
#include <cstdint>
#include <fstream>
#include <limits>
#include <stdexcept>

List::List(List* list, int v) : owner(list), head(list->head), tail(list->tail), value(v) {}
List::List(const char* filename) {
    std::ifstream in(filename, std::ios::binary);
    char magic[4];
    std::uint32_t n;
    if (!in.read(magic, 4) || std::string(magic, 4) != "LST1" ||
        !in.read(reinterpret_cast<char*>(&n), sizeof n) ||
        n > static_cast<std::uint32_t>(std::numeric_limits<int>::max()))
        throw std::runtime_error("Invalid list file");
    try {
        for (std::uint32_t i = 0; i < n; ++i) {
            std::int32_t v;
            if (!in.read(reinterpret_cast<char*>(&v), sizeof v))
                throw std::runtime_error("Truncated list");
            add(v);
        }
        if (in.peek() != std::char_traits<char>::eof())
            throw std::runtime_error("Unexpected list data");
    } catch (...) {
        while (head) remove(head);
        throw;
    }
}
List::~List() {
    if (owner == this) while (head) remove(head);
}
void List::add(int v) {
    if (owner->count == std::numeric_limits<int>::max()) throw std::length_error("List too large");
    auto* node = new List(owner, v);
    node->previous = tail;
    if (tail) tail->next = node;
    else head = node;
    tail = node;
    ++owner->count;
}
void List::remove(List* node) {
    if (!node || node == owner || node->owner != owner)
        throw std::invalid_argument("Element does not belong to list");
    if (node->previous) node->previous->next = node->next;
    else head = node->next;
    if (node->next) node->next->previous = node->previous;
    else tail = node->previous;
    --owner->count;
    delete node;
}
int List::size() const { return owner->count; }
void List::serialize(const char* filename) const {
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    out.write("LST1", 4);
    auto n = static_cast<std::uint32_t>(owner->count);
    out.write(reinterpret_cast<const char*>(&n), sizeof n);
    for (auto* p = head; p; p = p->next) {
        auto v = static_cast<std::int32_t>(p->value);
        out.write(reinterpret_cast<const char*>(&v), sizeof v);
    }
    out.close();
    if (!out) throw std::runtime_error("Cannot write list");
}
