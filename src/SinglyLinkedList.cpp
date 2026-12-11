#include "SinglyLinkedList.hpp"
#include <iostream>

SinglyLinkedList::Node::Node(int val) : data(val), next(nullptr) {}

SinglyLinkedList::SinglyLinkedList() : head(nullptr) {}

SinglyLinkedList::~SinglyLinkedList() {
    // Пока голова не упрется в пустоту, удаляем узлы по одному с начала
    while (head != nullptr) {
        Node* temp = head; // 1. Сохраняем адрес текущего первого узла во временный указатель
        head = head->next; // 2. Переставляем голову на второй узел (если не сделать этого до delete, адрес потеряется)
        delete temp;       // 3. Освобождаем память по сохраненному адресу
    }
}

void SinglyLinkedList::pushFront(int val) {
    // Оператор `new` выделяет память в "куче" (Heap) и возвращает адрес созданного объекта
    Node* newNode = new Node(val);
    newNode->next = head; // Новый узел теперь указывает на бывшую голову
    head = newNode;       // Самой головой становится новый узел
}

void SinglyLinkedList::pushBack(int val) {
    Node* newNode = new Node(val);

    // Если список пуст, новый узел сразу становится головой
    if (head == nullptr) {
        head = newNode;
        return;
    }

    // Заводим указатель-"бегунок", скопировав адрес головы.
    // Нельзя двигать сам `head`, иначе мы потеряем начало списка!
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next; // Перепрыгиваем по адресам вперед
    }

    // Когда цикл завершился, `current` указывает на последний узел. Привязываем к нему новый.
    current->next = newNode;
}

void SinglyLinkedList::popFront() {
    if (head == nullptr) return; // Защита от попытки удалить из пустого списка

    Node* temp = head;
    head = head->next;
    delete temp;
}

void SinglyLinkedList::print() const {
    Node* current = head;
    std::cout << "SinglyLinkedList: ";
    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }
    std::cout << "nullptr" << std::endl;
}