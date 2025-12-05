#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>
using namespace std;

struct Node {
    int key;
    Node **forward;
    Node(int key, int level) {
        this->key = key;
        forward = new Node*[level + 1]();
    }
};

class SkipList {
    int maxLevel, level;
    float prob;
    Node *header;
public:
    SkipList(int maxLevel, float prob) {
        this->maxLevel = maxLevel;
        this->prob = prob;
        level = 0;
        header = new Node(-1, maxLevel);
    }
    int randomLevel() {
        int newLevel = 0;
        while (((float)rand() / RAND_MAX) < prob && newLevel < maxLevel)
            newLevel++;
        return newLevel;
    }
    void insert(int key) {
        Node *current = header;
        Node *update[maxLevel + 1];
        fill(update, update + maxLevel + 1, nullptr);
        for (int i = level; i >= 0; i--) {
            while (current->forward[i] && current->forward[i]->key < key)
                current = current->forward[i];
            update[i] = current;
        }
        current = current->forward[0];
        if (!current || current->key != key) {
            int newLevel = randomLevel();
            if (newLevel > level) {
                for (int i = level + 1; i <= newLevel; i++)
                    update[i] = header;
                level = newLevel;
            }
            Node *newNode = new Node(key, newLevel);
            for (int i = 0; i <= newLevel; i++) {
                newNode->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = newNode;
            }
        }
    }
    void display() {
        for (int i = 0; i <= level; i++) {
            Node *node = header->forward[i];
            cout << "Level " << i << ": ";
            while (node) {
                cout << node->key << " ";
                node = node->forward[i];
            }
            cout << "\n";
        }
    }
};

int main() {
    srand((unsigned)time(0));
    SkipList sl(3, 0.5);
    sl.insert(3);
    sl.insert(6);
    sl.insert(7);
    sl.insert(9);
    sl.display();
    return 0;
}
