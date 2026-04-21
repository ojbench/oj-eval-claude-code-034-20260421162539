#include <iostream>
#include <string>
#include "SkipList.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    SkipList<int> sl;
    int op, val;
    while (std::cin >> op >> val) {
        if (op == 0) sl.insert(val);
        else if (op == 1) sl.deleteItem(val);
        else if (op == 2) std::cout << (sl.search(val) ? "1" : "0") << "\n";
    }
    return 0;
}
