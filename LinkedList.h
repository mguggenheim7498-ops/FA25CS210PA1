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
            newNode->next = newNode;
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

    // Getter pointer head node
    Node<T>* getHead() const {
        return head;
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

    // Display list once around (stop at head again) 
    void display() const{
        Node<T>* curr = head;
        do {
            cout << "[Robot(" << curr -> data.name << ", Battery: "
            << curr -> data.battery << ")]";
            if(curr -> next != head) {
                cout << " -> ";
            }
            curr = curr -> next;
        } while (curr != head);
        cout << " (Circular)\n";
    }

    // Split into two circular lists
    void splitIntoTwo(LinkedList<T>& first, LinkedList<T>& second) {
        if(head == nullptr || head -> next == head) {
            first.clear();
            second.clear();
            if (head != nullptr) {
                first.append(head -> data);
                return;
            }
        } 

        Node<T>* fast = head;
        Node<T>* slow = head;

        while (fast -> next != head && fast -> next -> next != head) {
            slow = slow -> next;
            fast = fast -> next -> next;
        }

        if (fast -> next -> next == head) 
            fast = fast -> next;
        

        Node<T>* firstHead = head;
        Node<T>* secondHead = slow -> next;

        fast -> next = secondHead;
        slow -> next = firstHead;

        first.head = firstHead;
        first.tail = slow;
        second.head = secondHead;
        second.tail = fast;
        
    }
    

    // Merge another circular list into this one
    void mergeWith(LinkedList<T>& other) {

         Node<T>* curr = other.head;    

        do {
            append(curr -> data);        
            curr = curr -> next;
        } while (curr != other.head);
        
        other.clear();
    }
    // Calculate the average battery of robots
    int averageBattery() const {
        if (empty()) 
        return 0; 

        Node<T>* curr = head;
        int totalBattery = 0;
        int robotCount = 0;

        do {
            totalBattery += curr -> data.battery; 
            robotCount++;
            curr = curr->next;
        } while (curr != head);

        return (totalBattery) / robotCount; 
}
};

#endif
