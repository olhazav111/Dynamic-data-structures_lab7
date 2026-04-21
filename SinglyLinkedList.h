#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>

template <typename T>
class SinglyLinkedList {
private:
    std::shared_ptr<Node<T>> head;
    int size;

public:
    SinglyLinkedList() : head(nullptr), size(0) {}

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }

    void pushFront(T value) {
        auto newNode = std::make_shared<Node<T>>(value);
        newNode->next = head;
        head = newNode;
        size++;
    }

    void pushBack(T value) {
        auto newNode = std::make_shared<Node<T>>(value);

        if (!head) {
            head = newNode;
        } else {
            auto temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newNode;
        }
        size++;
    }

    void popFront() {
        if (isEmpty())
            throw std::out_of_range("List is empty");

        head = head->next;
        size--;
    }

    void popBack() {
        if (isEmpty())
            throw std::out_of_range("List is empty");

        if (!head->next) {
            head = nullptr;
        } else {
            auto temp = head;
            while (temp->next->next)
                temp = temp->next;
            temp->next = nullptr;
        }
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

        auto newNode = std::make_shared<Node<T>>(value);
        auto temp = head;

        for (int i = 0; i < index - 1; i++)
            temp = temp->next;

        newNode->next = temp->next;
        temp->next = newNode;
        size++;
    }

    void remove(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Invalid index");

        if (index == 0) {
            popFront();
            return;
        }

        auto temp = head;
        for (int i = 0; i < index - 1; i++)
            temp = temp->next;

        auto toDelete = temp->next;
        temp->next = temp->next->next;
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
            std::cout << temp->data << " -> ";
            temp = temp->next;
        }
        std::cout << "null\n";
    }
};
