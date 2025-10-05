#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
using namespace std;

// Node for Circular Linked List
template<typename T>
class Node {
public:
    T data;
    Node<T>* next;

    Node(const T& val) : data(val), next(nullptr) {}
};

// Circular Linked List
template<typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    bool empty() const { return head == nullptr; }
    int size() const { return count; }

    // Append new node at tail (maintain circular link)
    void append(const T& value) {

        Node<T>* newNode = new Node<T>(value);
        if (empty()) {
            head = newNode;
            tail = newNode;
        } else {
            tail -> next = newNode;
            newNode -> next = head;
            tail = newNode;
        }
        count++;
    }

    // Return reference to head’s data
    T& front() {
        return head -> data;
    }

    // Update head’s data
    void set_front(const T& value) {
        head -> data = value;
    }

    // Remove head node safely
    void pop_front() {
        
       Node<T>* oldHead = head;
       head = head -> next;
       tail -> next = head;
       delete oldHead;
       
    }

    // Advance head and tail one step (rotate)
    void rotate() {
        tail = tail -> next;
        head = head -> next;
    }

    void clear() {
        if (head == nullptr) return;
    
        Node<T>* curr = head;
        tail -> next = nullptr;
    
        while (curr) {
            Node<T>* temp = curr->next;
            delete curr;
            curr = temp;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // TODO: Display list once around (stop at head again)
    void display() const;

    // TODO: Split into two circular lists
    void splitIntoTwo(LinkedList<T>& first, LinkedList<T>& second);

    // TODO: Merge another circular list into this one
    void mergeWith(LinkedList<T>& other);
};

#endif
