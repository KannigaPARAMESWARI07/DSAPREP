#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
using namespace std;

// Node structure for Doubly Linked List
struct Node {
    int data;       // Data stored in the node
    Node* prev;     // Pointer to previous node
    Node* next;     // Pointer to next node

    // Constructor
    Node(int value) {
        data = value;
        prev = NULL;
        next = NULL;
    }
};

// Doubly Linked List class
class DoublyLinkedList {
private:
    Node* head;   // Pointer to first node
    Node* tail;   // Pointer to last node

public:
    // Constructor
    DoublyLinkedList() {
        head = NULL;
        tail = NULL;
    }

    // Destructor (free memory)
    ~DoublyLinkedList() {
        Node* current = head;
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    // Insert at front
    void insertAtFront(int value) {
        Node* newNode = new Node(value);
        if (head == NULL) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    // Insert at end
    void insertAtEnd(int value) {
        Node* newNode = new Node(value);
        if (tail == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Insert at given position (1-based index)
    void insertAtPosition(int pos, int value) {
        if (pos <= 0) {
            cout << "Invalid position!" << endl;
            return;
        }

        if (pos == 1) { // insert at front
            insertAtFront(value);
            return;
        }

        Node* newNode = new Node(value);
        Node* current = head;

        // Traverse to (pos-1)th node
        for (int i = 1; current != NULL && i < pos - 1; i++) {
            current = current->next;
        }

        if (current == NULL) { // position out of range
            cout << "Position out of range!" << endl;
            delete newNode;
            return;
        }

        // If inserting at end
        if (current->next == NULL) {
            insertAtEnd(value);
            delete newNode; // we already inserted inside insertAtEnd
            return;
        }

        // Insert between nodes
        newNode->next = current->next;
        newNode->prev = current;
        current->next->prev = newNode;
        current->next = newNode;
    }

    // Delete from front
    int deleteFromFront() {
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return -1;
        }

        Node* temp = head;
        int value = temp->data;

        head = head->next;
        if (head != NULL)
            head->prev = NULL;
        else
            tail = NULL; // list became empty

        delete temp;
        return value;
    }

    // Delete from end
    int deleteFromEnd() {
        if (tail == NULL) {
            cout << "List is empty!" << endl;
            return -1;
        }

        Node* temp = tail;
        int value = temp->data;

        tail = tail->prev;
        if (tail != NULL)
            tail->next = NULL;
        else
            head = NULL; // list became empty

        delete temp;
        return value;
    }

    // Delete from given position (1-based index)
    int deleteFromPosition(int pos) {
        if (pos <= 0 || head == NULL) {
            cout << "Invalid position or empty list!" << endl;
            return -1;
        }

        if (pos == 1) {
            return deleteFromFront();
        }

        Node* current = head;
        for (int i = 1; current != NULL && i < pos; i++) {
            current = current->next;
        }

        if (current == NULL) {
            cout << "Position out of range!" << endl;
            return -1;
        }

        int value = current->data;

        if (current->next != NULL)
            current->next->prev = current->prev;
        else
            tail = current->prev; // deleting last node

        if (current->prev != NULL)
            current->prev->next = current->next;

        delete current;
        return value;
    }

    // Display list from front to rear
    void displayForward() {
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* current = head;
        cout << "List (front ? rear): ";
        while (current != NULL) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    // Display list from rear to front
    void displayBackward() {
        if (tail == NULL) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* current = tail;
        cout << "List (rear ? front): ";
        while (current != NULL) {
            cout << current->data << " ";
            current = current->prev;
        }
        cout << endl;
    }

    // Check if list is empty
    bool isEmpty() {
        return head == NULL;
    }
};

#endif
