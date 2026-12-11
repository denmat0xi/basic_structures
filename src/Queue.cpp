#include "Queue.hpp"
#include <stdexcept>

Queue::Node::Node(int val) : data(val), next(nullptr) {}

Queue::Queue() : frontNode(nullptr), rearNode(nullptr) {}

Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

bool Queue::isEmpty() const {
    return frontNode == nullptr;
}

void Queue::enqueue(int val) {
    Node* newNode = new Node(val);

    // Если очередь была пуста, первый вошедший является и началом, и концом очереди
    if (isEmpty()) {
        frontNode = rearNode = newNode;
        return;
    }

    rearNode->next = newNode; // Текущий последний элемент теперь указывает на новичка
    rearNode = newNode;       // Новичок становится новым концом очереди
}

void Queue::dequeue() {
    if (isEmpty()) {
        throw std::underflow_error("Queue underflow: попытка извлечь элемент из пустой очереди.");
    }

    Node* temp = frontNode;      // Запоминаем первого в очереди
    frontNode = frontNode->next; // Вторым становится первый

    // ВАЖНЫЙ НЮАНС: если мы удалили последнего оставшегося человека и `frontNode` стал `nullptr`,
    // указатель `rearNode` все еще хранит старый адрес удаленной памяти (висячий указатель — Dangling Pointer).
    // Его обязательно нужно обнулить!
    if (frontNode == nullptr) {
        rearNode = nullptr;
    }

    delete temp;
}

const int& Queue::front() const {
    if (isEmpty()) {
        throw std::underflow_error("Queue is empty: очередь пуста.");
    }
    return frontNode->data;
}