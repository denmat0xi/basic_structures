/**
 * @file main.cpp
 * @brief Главный файл программы: демонстрация работы всех 5 структур данных
 *        и наглядный разбор разницы между значениями, ссылками и указателями в C++.
 */

#include <iostream>
#include <clocale>

// Подключаем заголовочные файлы наших структур данных.
// Кавычки "" говорят компилятору искать файлы в папке текущего проекта.
#include "SinglyLinkedList.hpp"
#include "DoublyLinkedList.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "BinarySearchTree.hpp"

/**
 * @brief Вспомогательная функция для демонстрации разницы между:
 *        1) Передачей по значению (копия)
 *        2) Передачей по ссылке (`int&`)
 *        3) Передачей по указателю (`int*`)
 */
void demonstratePointersAndReferences() {
    std::cout << "=== 0. МИНИ-ШПАРГАЛКА: ЗНАЧЕНИЕ vs ССЫЛКА vs УКАЗАТЕЛЬ ===" << std::endl;

    int original = 10;

    // 1. Указатель хранит АДРЕС переменной. Оператор `&` перед переменной берет её адрес в памяти.
    int* ptr = &original;

    // 2. Ссылка — это ВТОРОЕ ИМЯ (псевдоним) для той же самой ячейки памяти.
    int& ref = original;

    std::cout << "Исходное значение original: " << original << std::endl;
    std::cout << "Адрес переменной в RAM (ptr): " << ptr << std::endl;

    // Меняем значение через ссылку (синтаксис как у обычной переменной):
    ref = 25;
    std::cout << "После ref = 25 -> original = " << original << std::endl;

    // Меняем значение через указатель (нужно разыменовать через `*ptr`):
    *ptr = 50;
    std::cout << "После *ptr = 50 -> original = " << original << std::endl;
    std::cout << "-----------------------------------------------------------\n" << std::endl;
}

int main() {
    // Настройка локали для корректного отображения кириллицы в консоли
    std::setlocale(LC_ALL, "Russian");

    // 0. Демонстрация указателей и ссылок
    demonstratePointersAndReferences();

    // 1. Односвязный список
    std::cout << "=== 1. ОДНОСВЯЗНЫЙ СПИСОК ===" << std::endl;
    SinglyLinkedList sList;
    sList.pushBack(10);
    sList.pushBack(20);
    sList.pushFront(5); // Встанет перед 10
    sList.print();      // Ожидаем: 5 -> 10 -> 20 -> nullptr
    sList.popFront();   // Удалит 5
    sList.print();      // Ожидаем: 10 -> 20 -> nullptr

    // 2. Двусвязный список
    std::cout << "\n=== 2. ДВУСВЯЗНЫЙ СПИСОК ===" << std::endl;
    DoublyLinkedList dList;
    dList.pushBack(100);
    dList.pushBack(200);
    dList.pushBack(300);
    dList.printForward();  // 100 <-> 200 <-> 300
    dList.printBackward(); // 300 <-> 200 <-> 100
    dList.popBack();       // Удалит 300 за O(1)
    dList.printForward();  // 100 <-> 200

    // 3. Стек (LIFO)
    std::cout << "\n=== 3. СТЕК (LIFO: Последним пришел — первым вышел) ===" << std::endl;
    Stack stack;
    stack.push(1);
    stack.push(2);
    stack.push(3); // 3 на самой вершине
    std::cout << "На вершине стека (peek): " << stack.peek() << std::endl;
    stack.pop();   // Снимаем 3
    std::cout << "После pop() на вершине: " << stack.peek() << std::endl;

    // 4. Очередь (FIFO)
    std::cout << "\n=== 4. ОЧЕРЕДЬ (FIFO: Первым пришел — первым вышел) ===" << std::endl;
    Queue queue;
    queue.enqueue(10); // Пришел первым
    queue.enqueue(20);
    queue.enqueue(30); // Пришел последним
    std::cout << "Первый в очереди (front): " << queue.front() << std::endl;
    queue.dequeue();   // Обслужили 10
    std::cout << "После dequeue() первый:   " << queue.front() << std::endl;

    // 5. Бинарное дерево поиска (BST)
    std::cout << "\n=== 5. БИНАРНОЕ ДЕРЕВО ПОИСКА (BST) ===" << std::endl;
    BinarySearchTree bst;
    bst.insert(50); // Станет корнем (root)
    bst.insert(30); // Пойдет влево от 50
    bst.insert(70); // Пойдет вправо от 50
    bst.insert(20); // Пойдет влево от 30
    bst.insert(40); // Пойдет вправо от 30
    bst.printSorted(); // Выведет: 20 30 40 50 70
    std::cout << "Поиск числа 40: " << (bst.contains(40) ? "Найдено" : "Не найдено") << std::endl;
    std::cout << "Поиск числа 99: " << (bst.contains(99) ? "Найдено" : "Не найдено") << std::endl;

    // При выходе из `main()` автоматически сработают деструкторы (~SinglyLinkedList,
    // ~DoublyLinkedList, ~Stack, ~Queue, ~BinarySearchTree) и очистят всю выделенную память.
    return 0;
}