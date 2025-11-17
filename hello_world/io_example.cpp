#include <iostream>
#include <string>
#include <vector>

// To Run:  ./a.out < hello_world/io_example_input.txt

struct Entry {
    std::string s;
    double d;
};

std::ostream& operator<<(std::ostream& os, const Entry& e) {
    os << e.s << ", " << e.d;
    return os;
}

int main(int argc, const char* argv[]) {
    int N;
    std::cin >> N;
    
    std::vector<Entry> entries;
    for (int i=0; i < N; ++i) {
        Entry e;
        std::cin >> e.s >> e.d;
        entries.push_back(std::move(e));
    }

    for (const auto& e: entries) {
        std::cout << e << "\n";
    }
    return 0;
}
