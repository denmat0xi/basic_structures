#include "BinarySearchTree.hpp"
#include <iostream>

BinarySearchTree::Node::Node(int val) : data(val), left(nullptr), right(nullptr) {}

BinarySearchTree::BinarySearchTree() : root(nullptr) {}

BinarySearchTree::~BinarySearchTree() {
    destroyRecursive(root);
}

void BinarySearchTree::insertRecursive(Node*& node, int val) {
    // Базовый случай рекурсии: мы спустились до пустого указателя (`nullptr`).
    // Поскольку `node` передан по ссылке (`Node*&`), присваивание ниже напрямую
    // запишет адрес нового узла в `root` или в `parent->left` / `parent->right`.
    if (node == nullptr) {
        node = new Node(val);
        return;
    }

    // Рекурсивный шаг: выбираем ветку согласно инварианту BST
    if (val < node->data) {
        insertRecursive(node->left, val);  // Идем в левое поддерево
    } else {
        insertRecursive(node->right, val); // Идем в правое поддерево
    }
}

bool BinarySearchTree::searchRecursive(Node* node, int val) const {
    if (node == nullptr) return false; // Дошли до тупика — элемента в дереве нет
    if (node->data == val) return true; // Элемент найден

    if (val < node->data) {
        return searchRecursive(node->left, val);
    }
    return searchRecursive(node->right, val);
}

void BinarySearchTree::inOrderRecursive(Node* node) const {
    if (node == nullptr) return;

    inOrderRecursive(node->left);  // 1. Сначала распечатать всё, что меньше
    std::cout << node->data << " "; // 2. Затем распечатать сам узел
    inOrderRecursive(node->right); // 3. Затем распечатать всё, что больше
}

void BinarySearchTree::destroyRecursive(Node* node) {
    if (node == nullptr) return;

    destroyRecursive(node->left);  // Сначала освобождаем левое поддерево
    destroyRecursive(node->right); // Затем освобождаем правое поддерево
    delete node;                   // И только в самом конце удаляем текущий узел
}

void BinarySearchTree::insert(int val) {
    insertRecursive(root, val);
}

bool BinarySearchTree::contains(int val) const {
    return searchRecursive(root, val);
}

void BinarySearchTree::printSorted() const {
    std::cout << "BinarySearchTree (In-order): ";
    inOrderRecursive(root);
    std::cout << std::endl;
}