#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <string>
using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;
    Node(const T& item) {
        data = item;
        next = nullptr;
    }

};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    int size;
public:
    LinkedList() {
        size = 0;
        head = nullptr;
    }

    bool isEmpty() {
        return size == 0;
    }

    void insertFirst(T item) {
        Node<T>* n = new Node<T>(item);
        n->next = head;
        head = n;
        size++;
    }

    void insertLast(T item) {
        if (isEmpty() == true) {
            insertFirst(item);
            return;
        }
        Node<T>* temp = head;

        while (temp -> next != nullptr) {
            temp = temp -> next;
        }
        Node<T>* n = new Node<T>(item);
        temp -> next = n;
        size++;
    }

    T* findById(string id) {
        Node<T>* temp = head;
        while (temp != nullptr) {
            if (temp -> data.getId() == id)
                return &temp -> data;
            temp = temp -> next;
        }
        return nullptr;
    }

    bool RemoveById(string id) {
        if (isEmpty()) {
            return false;
        }
        if (head -> data.getId() == id) {
            Node<T>* delptr = head;
            head = head -> next;
            delete delptr;
            size--;
            return true;
        }
        Node<T>* temp = head;
        while (temp -> next != nullptr) {
            if (temp -> next -> data.getId() == id) {
                Node<T>* delptr = temp -> next;
                temp -> next = temp -> next -> next;
                delete delptr;
                size--;
                return true;
            }
            temp = temp -> next;
        }
        return false;

    }

    Node<T>* getHead() {
        return head;
    }
    
};

#endif
