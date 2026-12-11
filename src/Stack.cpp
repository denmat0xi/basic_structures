#include "Stack.hpp"
#include <stdexcept> // Необходимо для стандартного исключения std::underflow_error

Stack::Node::Node(int val, Node* nextNode) : data(val), next(nextNode) {}

Stack::Stack() : topNode(nullptr) {}

Stack::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

bool Stack::isEmpty() const {
    return topNode == nullptr;
}

void Stack::push(int val) {
    // Создаем новый узел, чей указатель `next` сразу смотрит на текущую вершину `topNode`.
    // Затем обновляем `topNode`, чтобы он указывал на этот новый узел.
    topNode = new Node(val, topNode);
}

void Stack::pop() {
    if (isEmpty()) {
        throw std::underflow_error("Stack underflow: попытка удалить элемент из пустого стека.");
    }
    Node* temp = topNode;    // Запоминаем верхнюю "тарелку"
    topNode = topNode->next; // Новой вершиной становится тарелка, лежавшая под ней
    delete temp;             // Уничтожаем снятую тарелку
}

const int& Stack::peek() const {
    if (isEmpty()) {
        throw std::underflow_error("Stack is empty: невозможно прочитать вершину пустого стека.");
    }
    return topNode->data;
}