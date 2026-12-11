#include "DoublyLinkedList.hpp"
#include <iostream>

DoublyLinkedList::Node::Node(int val) : data(val), next(nullptr), prev(nullptr) {}

DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr) {}

DoublyLinkedList::~DoublyLinkedList() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

void DoublyLinkedList::pushBack(int val) {
    Node* newNode = new Node(val);

    // Случай 1: Список пуст. Единственный узел является одновременно и головой, и хвостом.
    if (head == nullptr) {
        head = tail = newNode;
        return;
    }

    // Случай 2: В списке уже есть элементы. Связываем старый хвост и новый узел взаимно:
    tail->next = newNode; // Старый хвост теперь смотрит вперед на новый узел
    newNode->prev = tail; // Новый узел смотрит назад на старый хвост
    tail = newNode;       // Передвигаем указатель хвоста на новый узел
}

void DoublyLinkedList::popBack() {
    if (tail == nullptr) return;

    Node* temp = tail;
    if (head == tail) {
        // В списке был ровно 1 элемент
        head = tail = nullptr;
    } else {
        tail = tail->prev;    // Откатываем хвост на один узел назад
        tail->next = nullptr; // Обрываем связь с удаляемым узлом
    }
    delete temp;
}

void DoublyLinkedList::printForward() const {
    Node* current = head;
    std::cout << "DoublyLinkedList (вперед): nullptr <- ";
    while (current != nullptr) {
        std::cout << current->data << (current->next ? " <-> " : " -> ");
        current = current->next;
    }
    std::cout << "nullptr" << std::endl;
}

void DoublyLinkedList::printBackward() const {
    Node* current = tail;
    std::cout << "DoublyLinkedList (назад):  nullptr <- ";
    while (current != nullptr) {
        std::cout << current->data << (current->prev ? " <-> " : " -> ");
        current = current->prev; // Используем указатель `prev` для движения назад
    }
    std::cout << "nullptr" << std::endl;
}