#ifndef SKIP_LIST_HPP
#define SKIP_LIST_HPP

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

template<typename T>
class SkipList {
private:
    struct Node {
        T value;
        std::vector<Node*> next;

        Node(const T& val, int level) : value(val), next(level, nullptr) {}
        Node(int level) : next(level, nullptr) {} // Special constructor for head
    };

    Node* head;
    int maxLevel;
    float p;
    int currentLevel;

    int randomLevel() {
        int lvl = 1;
        while ((float)std::rand() / RAND_MAX < p && lvl < maxLevel) {
            lvl++;
        }
        return lvl;
    }

public:
    SkipList() : maxLevel(20), p(0.5), currentLevel(1) {
        // Use reinterpret_cast to avoid default construction of T in head node
        head = static_cast<Node*>(operator new(sizeof(Node)));
        new (&head->next) std::vector<Node*>(maxLevel, nullptr);
        std::srand(std::time(0));
    }

    ~SkipList() {
        Node* curr = head->next[0];
        while (curr) {
            Node* nextNode = curr->next[0];
            delete curr;
            curr = nextNode;
        }
        head->next.~vector<Node*>();
        operator delete(head);
    }

    // Insert a value into the skip list. If the value already exists, do nothing.
    void insert(const T & item) {
        std::vector<Node*> update(maxLevel, nullptr);
        Node* curr = head;
        for (int i = currentLevel - 1; i >= 0; i--) {
            while (curr->next[i] && curr->next[i]->value < item) {
                curr = curr->next[i];
            }
            update[i] = curr;
        }

        Node* nextNode = update[0]->next[0];

        if (nextNode && !(item < nextNode->value) && !(nextNode->value < item)) {
            // Item already exists
            return;
        }

        int lvl = randomLevel();
        if (lvl > currentLevel) {
            for (int i = currentLevel; i < lvl; i++) {
                update[i] = head;
            }
            currentLevel = lvl;
        }

        Node* newNode = new Node(item, lvl);
        for (int i = 0; i < lvl; i++) {
            newNode->next[i] = update[i]->next[i];
            update[i]->next[i] = newNode;
        }
    }

    // Search for a value in the skip list
    bool search(const T & item) {
        Node* curr = head;
        for (int i = currentLevel - 1; i >= 0; i--) {
            while (curr->next[i] && curr->next[i]->value < item) {
                curr = curr->next[i];
            }
        }
        curr = curr->next[0];
        return curr && !(item < curr->value) && !(curr->value < item);
    }

    // Delete a value from the skip list. If the value does not exist in the skip list, do nothing.
    void deleteItem(const T & item) {
        std::vector<Node*> update(maxLevel, nullptr);
        Node* curr = head;
        for (int i = currentLevel - 1; i >= 0; i--) {
            while (curr->next[i] && curr->next[i]->value < item) {
                curr = curr->next[i];
            }
            update[i] = curr;
        }

        Node* target = update[0]->next[0];

        if (target && !(item < target->value) && !(target->value < item)) {
            for (int i = 0; i < currentLevel; i++) {
                if (update[i]->next[i] != target) break;
                update[i]->next[i] = target->next[i];
            }
            delete target;
            while (currentLevel > 1 && head->next[currentLevel - 1] == nullptr) {
                currentLevel--;
            }
        }
    }
};

#endif
