#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>

template <typename T>
class DoublyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    std::shared_ptr<Node<T>> tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }

    void pushFront(T value) {
        auto newNode = std::make_shared<Node<T>>(value);

        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void pushBack(T value) {
        auto newNode = std::make_shared<Node<T>>(value);

        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void popFront() {
        if (isEmpty())
            throw std::out_of_range("List is empty");

        head = head->next;
        if (head)
            head->prev.reset();
        else
            tail = nullptr;

        size--;
    }

    void popBack() {
        if (isEmpty())
            throw std::out_of_range("List is empty");

        auto prevNode = tail->prev.lock();
        tail = prevNode;

        if (tail)
            tail->next = nullptr;
        else
            head = nullptr;

        size--;
    }


  T& get(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");

        auto temp = head;
        for (int i = 0; i < index; i++)
            temp = temp->next;

        return temp->data;
    }

    void insert(int index, T value) {
        if (index < 0 || index > size)
            throw std::out_of_range("Invalid index");

        if (index == 0) {
            pushFront(value);
            return;
        }

        if (index == size) {
            pushBack(value);
            return;
        }

        auto newNode = std::make_shared<Node<T>>(value);
        auto temp = head;

        for (int i = 0; i < index; i++)
            temp = temp->next;

        auto prevNode = temp->prev.lock();

        newNode->prev = prevNode;
        newNode->next = temp;

        prevNode->next = newNode;
        temp->prev = newNode;

        size++;
    }

    void remove(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");

        if (index == 0) {
            popFront();
            return;
        }

        if (index == size - 1) {
            popBack();
            return;
        }

        auto temp = head;
        for (int i = 0; i < index; i++)
            temp = temp->next;

        auto prevNode = temp->prev.lock();

        prevNode->next = temp->next;
        temp->next->prev = prevNode;

        size--;
    }

    int find(T value) {
        auto temp = head;
        int index = 0;

        while (temp) {
            if (temp->data == value)
                return index;
            temp = temp->next;
            index++;
        }
        return -1;
    }

    void print() {
        auto temp = head;
        while (temp) {
            std::cout << temp->data << " <-> ";
            temp = temp->next;
        }
        std::cout << "null\n";
    }
};
