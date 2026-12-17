#include "Index.h"
#include "common.h"

int main(int argc, char** argv) {
    try {
        if (argc != 4) throw std::invalid_argument("Usage: index_search LIST INDEX NUMBER");
        int value = number(argv[3]);
        List list(argv[1]);
        Index index(argv[2], &list);
        auto result = index.search(value);
        if (result->exact) std::cout << "Exact: " << result->exact->value << '\n';
        else {
            if (result->first) std::cout << "Nearest: " << result->first->value << '\n';
            if (result->second) std::cout << "Second: " << result->second->value << '\n';
            if (!result->first && !result->second) std::cout << "List is empty\n";
        }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
