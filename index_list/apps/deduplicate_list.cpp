#include "List.h"
#include "common.h"
#include <unordered_set>

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::invalid_argument("Usage: deduplicate_list LIST");
        List list(argv[1]);
        std::unordered_set<int> seen;
        int original = list.size();
        for (auto* p = list.head; p;) {
            auto* next = p->next;
            if (!seen.insert(p->value).second) list.remove(p);
            p = next;
        }
        list.serialize(argv[1]);
        std::cout << "Removed " << original - list.size() << " duplicates\n";
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
