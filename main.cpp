#include <iostream>
#include <string>
#include "SkipList.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    SkipList<int> sl;
    int op;
    int val;
    while (std::cin >> op >> val) {
        if (op == 0) { // insert
            sl.insert(val);
        } else if (op == 1) { // delete
            sl.deleteItem(val);
        } else if (op == 2) { // search
            if (sl.search(val)) {
                std::cout << "1" << "\n";
            } else {
                std::cout << "0" << "\n";
            }
        }
    }
    return 0;
}
