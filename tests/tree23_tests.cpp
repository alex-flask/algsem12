#include "../include/2-3.h"

#include <cassert>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

void testFind()
{
    Node left{{1, 3}, {}, 2};
    Node middle{{6, 8}, {}, 2};
    Node right{{11, 13}, {}, 2};
    Node root{{5, 10}, {&left, &middle, &right}, 2};

    assert(find(nullptr, 5) == nullptr);
    for (int key : {5, 10}) assert(find(&root, key) == &root);
    for (int key : {1, 3}) assert(find(&root, key) == &left);
    for (int key : {6, 8}) assert(find(&root, key) == &middle);
    for (int key : {11, 13}) assert(find(&root, key) == &right);
    for (int key : {0, 4, 7, 9, 12, 14}) assert(find(&root, key) == nullptr);
}

void testRemove()
{
    Node::merges = 0;
    Node::borrows = 0;
    assert(remove(nullptr, 1) == nullptr);

    Node* root = new Node{{5}, {
        new Node{{1}, {}, 1},
        new Node{{7, 9}, {}, 2}
    }, 1};

    root = remove(root, 99);
    assert(root->count == 1 && find(root, 5) == root);
    assert(Node::merges == 0 && Node::borrows == 0);

    root = remove(root, 1);
    assert(find(root, 1) == nullptr);
    assert(find(root, 7) == root && Node::borrows == 1);

    root = remove(root, 7);
    assert(find(root, 7) == nullptr);
    assert(root->count == 2 && root->children[0] == nullptr);
    assert(find(root, 5) == root && find(root, 9) == root);
    assert(Node::merges == 1);

    root = remove(root, 5);
    assert(find(root, 9) == root && find(root, 5) == nullptr);
    root = remove(root, 9);
    assert(root == nullptr);

    Node::merges = 0;
    Node::borrows = 0;
}

std::string captureStats(Node* root)
{
    std::ostringstream output;
    auto* original = std::cout.rdbuf(output.rdbuf());
    printStats(root);
    std::cout.rdbuf(original);
    return output.str();
}

void testPrintStats()
{
    assert(captureStats(nullptr).find("Количество вершин: 0\n") != std::string::npos);

    Node left{{1}, {}, 1};
    Node right{{7, 9}, {}, 2};
    Node root{{5}, {&left, &right}, 1};
    Node::splits = 2;
    Node::merges = 3;
    Node::borrows = 4;
    assert(captureStats(&root) ==
           "Количество ключей: 4\n"
           "Количество вершин: 3\n"
           "Количество 2-вершин: 2\n"
           "Количество 3-вершин: 1\n"
           "Количество листьев: 2\n"
           "Высота дерева: 1\n"
           "Количество разделений: 2\n"
           "Количество слияний: 3\n"
           "Количество заимствований: 4\n");
    Node::splits = Node::merges = Node::borrows = 0;
}

// Build a valid fixture directly while insert is a stub.
Node* buildFixture(std::set<int>::const_iterator& key, int size, int maxChildSize)
{
    if (size == 0)
        return nullptr;

    Node* node = new Node{};
    if (maxChildSize == 0) {
        node->count = size;
        for (int i = 0; i < size; ++i)
            node->keys[i] = *key++;
        return node;
    }

    node->count = size <= 2 * maxChildSize + 1 ? 1 : 2;
    int childCount = node->count + 1;
    int childKeys = size - node->count;

    for (int i = 0; i < childCount; ++i) {
        int childSize = childKeys / childCount + (i < childKeys % childCount);
        node->children[i] = buildFixture(key, childSize, (maxChildSize - 2) / 3);
        if (i < node->count)
            node->keys[i] = *key++;
    }
    return node;
}

void testDataset(const std::vector<int>& data)
{
    const std::set<int> keys(data.begin(), data.end());
    int size = static_cast<int>(keys.size());
    int maxChildSize = 0;
    while (size > 3 * maxChildSize + 2)
        maxChildSize = 3 * maxChildSize + 2;

    auto key = keys.begin();
    Node* root = buildFixture(key, size, maxChildSize);
    assert(key == keys.end());
    for (int value : data)
        assert(find(root, value) != nullptr);

    for (int value : data) {
        root = remove(root, value);
        assert(find(root, value) == nullptr);
    }
    assert(root == nullptr);
}

void testSeminar11Datasets()
{
    std::vector<int> data(10000);

    std::srand(1);
    for (int& value : data)
        value = std::rand() % 100000;
    testDataset(data);

    std::iota(data.begin(), data.end(), 1);
    testDataset(data);

    std::vector<int> hotspot(10000, 42);
    std::srand(1);
    for (std::size_t i = 5000; i < hotspot.size(); ++i)
        hotspot[i] = std::rand() % 100000;
    testDataset(hotspot);
}

void testInsertStub()
{
    Node root{{5}, {}, 1};
    assert(insert(nullptr, 3) == nullptr);
    assert(insert(&root, 3) == &root);
    assert(root.count == 1 && root.keys[0] == 5);
}

}  // namespace

int main()
{
    testFind();
    testRemove();
    testPrintStats();
    testInsertStub();
    testSeminar11Datasets();
    std::cout << "Все тесты пройдены\n";
}
