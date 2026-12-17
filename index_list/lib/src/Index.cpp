#include "Index.h"
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

namespace {
std::uint64_t fingerprint(List* list) {
    std::uint64_t h = 14695981039346656037ull;
    for (auto* p = list->head; p; p = p->next) {
        h ^= static_cast<std::uint32_t>(p->value);
        h *= 1099511628211ull;
    }
    return h;
}
template<class T> void write(std::ostream& out, T v) {
    out.write(reinterpret_cast<const char*>(&v), sizeof v);
}
template<class T> T read(std::istream& in) {
    T v;
    if (!in.read(reinterpret_cast<char*>(&v), sizeof v))
        throw std::runtime_error("Truncated index");
    return v;
}
}
Index::Index(List* list) : source(list) {
    if (!list) throw std::invalid_argument("Null list");
    for (auto* p = list->head; p; p = p->next) elements.push_back(p);
    rebalance();
}
Index::Index(const char* filename, List* list) : source(list) {
    if (!list) throw std::invalid_argument("Null list");
    std::ifstream in(filename, std::ios::binary);
    char magic[4];
    if (!in.read(magic, 4) || std::string(magic, 4) != "IDX1")
        throw std::runtime_error("Invalid index file");
    auto n = read<std::uint32_t>(in);
    auto hash = read<std::uint64_t>(in);
    if (n != static_cast<std::uint32_t>(list->size()) || hash != fingerprint(list))
        throw std::runtime_error("Index does not match list");
    std::vector<List*> nodes;
    for (auto* p = list->head; p; p = p->next) nodes.push_back(p);
    std::unordered_set<std::uint32_t> seen;
    for (std::uint32_t i = 0; i < n; ++i) {
        auto pos = read<std::uint32_t>(in);
        if (pos >= n || !seen.insert(pos).second)
            throw std::runtime_error("Invalid index position");
        elements.push_back(nodes[pos]);
    }
    if (in.peek() != std::char_traits<char>::eof())
        throw std::runtime_error("Unexpected index data");
    rebalance();
}
Index::~Index() = default;
void Index::build(const std::vector<List*>& sorted, std::size_t begin, std::size_t end) {
    leftOwner.reset(); rightOwner.reset();
    left = right = nullptr;
    item = nullptr;
    if (begin == end) return;
    auto mid = begin + (end - begin) / 2;
    item = sorted[mid];
    if (begin < mid) {
        leftOwner.reset(new Index());
        leftOwner->build(sorted, begin, mid);
        left = leftOwner.get();
    }
    if (mid + 1 < end) {
        rightOwner.reset(new Index());
        rightOwner->build(sorted, mid + 1, end);
        right = rightOwner.get();
    }
}
void Index::rebalance() {
    std::stable_sort(elements.begin(), elements.end(),
        [](List* a, List* b) { return a->value < b->value; });
    build(elements, 0, elements.size());
}
void Index::add(List* element) {
    if (!element) throw std::invalid_argument("Null element");
    bool belongs = false;
    for (auto* p = source->head; p; p = p->next) if (p == element) belongs = true;
    if (!belongs || std::find(elements.begin(), elements.end(), element) != elements.end())
        throw std::invalid_argument("Invalid or already indexed element");
    elements.push_back(element);
    rebalance();
}
const SearchResult* Index::search(int value) const {
    result = {};
    // Search the balanced tree for an exact match.
    for (auto* node = this; node && node->item;) {
        if (node->item->value == value) {
            result.exact = node->item;
            return &result;
        }
        node = value < node->item->value ? node->left : node->right;
    }
    // The sorted references also allow choosing two distinct nearest values
    // when both are on the same side of the query.
    auto less = [](List* p, int v) { return p->value < v; };
    auto greater = [](int v, List* p) { return v < p->value; };
    auto distance = [value](List* p) {
        auto d = static_cast<std::int64_t>(p->value) - value;
        return d < 0 ? -d : d;
    };
    auto right = std::lower_bound(elements.begin(), elements.end(), value, less);
    auto left = right;
    for (int i = 0; i < 2; ++i) {
        List* lo = left == elements.begin() ? nullptr : *(left - 1);
        List* hi = right == elements.end() ? nullptr : *right;
        if (!lo && !hi) break;
        List* chosen;
        if (lo && (!hi || distance(lo) <= distance(hi))) {
            chosen = lo;
            left = std::lower_bound(elements.begin(), left, lo->value, less);
        } else {
            chosen = hi;
            right = std::upper_bound(right, elements.end(), hi->value, greater);
        }
        if (!result.first) result.first = chosen;
        else result.second = chosen;
    }
    return &result;
}
void Index::serialize(const char* filename) const {
    if (elements.size() != static_cast<std::size_t>(source->size()))
        throw std::runtime_error("Index is incomplete");
    std::unordered_map<List*, std::uint32_t> positions;
    std::uint32_t i = 0;
    for (auto* p = source->head; p; p = p->next) positions[p] = i++;
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    out.write("IDX1", 4);
    write(out, static_cast<std::uint32_t>(elements.size()));
    write(out, fingerprint(source));
    for (auto* p : elements) write(out, positions.at(p));
    out.close();
    if (!out) throw std::runtime_error("Cannot write index");
}
