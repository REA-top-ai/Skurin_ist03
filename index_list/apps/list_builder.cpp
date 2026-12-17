#include "List.h"
#include "common.h"

int main(int argc, char** argv) {
    try {
        if (argc < 2) throw std::invalid_argument("Usage: list_builder FILE [INTEGER ...]");
        List list;
        for (int i = 2; i < argc; ++i) list.add(number(argv[i]));
        list.serialize(argv[1]);
        std::cout << "Saved " << list.size() << " elements\n";
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
