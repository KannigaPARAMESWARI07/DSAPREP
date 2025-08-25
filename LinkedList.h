#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = NULL;   // initialize head to NULL
    }

    void addAtFirst(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = head;
        head = newNode;
    }

    void addAtLast(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* tempNode = head;
        while (tempNode->next != NULL) {
            tempNode = tempNode->next;
        }
        tempNode->next = newNode;
    }

    void addAtPosition(int value, int position) {
        if (position <= 0) {
            cout << "Invalid position!" << endl;
            return;
        }
        if (position == 1) {
            addAtFirst(value);
            return;
        }

        Node* newNode = new Node();
        newNode->data = value;

        Node* tempNode = head;
        for (int count = 1; count < position - 1 && tempNode != NULL; count++) {
            tempNode = tempNode->next;
        }

        if (tempNode == NULL) {
            cout << "Position out of range!" << endl;
            delete newNode;
            return;
        }

        newNode->next = tempNode->next;
        tempNode->next = newNode;
    }

    void deleteAtFirst() {
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* tempNode = head;
        head = head->next;
        delete tempNode;
    }

    void deleteAtLast() {
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return;
        }
        if (head->next == NULL) {
            delete head;
            head = NULL;
            return;
        }
        Node* tempNode = head;
        while (tempNode->next->next != NULL) {
            tempNode = tempNode->next;
        }
        delete tempNode->next;
        tempNode->next = NULL;
    }

    void deleteAtPosition(int position) {
        if (head == NULL) {
            cout << "List is empty!" << endl;
            return;
        }
        if (position <= 0) {
            cout << "Invalid position!" << endl;
            return;
        }
        if (position == 1) {
            deleteAtFirst();
            return;
        }

        Node* tempNode = head;
        for (int count = 1; count < position - 1 && tempNode != NULL; count++) {
            tempNode = tempNode->next;
        }

        if (tempNode == NULL || tempNode->next == NULL) {
            cout << "Position out of range!" << endl;
            return;
        }

        Node* deleteNode = tempNode->next;
        tempNode->next = deleteNode->next;
        delete deleteNode;
    }

    void display() {
        Node* tempNode = head;
        while (tempNode != NULL) {
            cout << tempNode->data << " -> ";
            tempNode = tempNode->next;
        }
        cout << "NULL" << endl;
    }

    void displayTop();   // ? Added declaration for peek
};

// ? Added definition for displayTop
void LinkedList::displayTop() {
    if (head == NULL) {
        cout << "Stack is empty!" << endl;
    } else {
        cout << head->data << endl;
    }
}

#endif
