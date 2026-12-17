#include "Index.h"
#include <cassert>
#include <cstdio>
#include <stdexcept>

int main() {
    List list;
    for (int v : {5, 1, 3, 3, 9}) list.add(v);
    assert(list.size() == 5 && list.head->value == 5 && list.tail->value == 9);
    Index index(&list);
    assert(index.search(3)->exact);
    auto gap = *index.search(4);
    assert(gap.first->value == 3 && gap.second->value == 5);
    assert(index.search(-1)->first->value == 1 && index.search(-1)->second->value == 3);
    assert(index.search(10)->first->value == 9 && index.search(10)->second->value == 5);
    list.serialize("test_list.bin");
    index.serialize("test_index.bin");
    List loaded("test_list.bin");
    Index restored("test_index.bin", &loaded);
    assert(restored.search(5)->exact->value == 5);
    loaded.remove(loaded.head);
    bool rejected = false;
    try { Index invalid("test_index.bin", &loaded); }
    catch (const std::runtime_error&) { rejected = true; }
    assert(rejected);
    std::remove("test_list.bin");
    std::remove("test_index.bin");
}
