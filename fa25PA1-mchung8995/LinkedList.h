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

    // TODO: Append new node at tail (maintain circular link)
    void append(const T& value) {
        //Creats a new node, if the list is empty it will point the node to itself
        //if not tail->next will point to the new node and the new node will point \
        //to the head, then it will update tail and count
        Node<T>* newNode = new Node<T>(value);

        if (empty()) {
            //The first node will point to itself
            head = tail = newNode;
            newNode->next = newNode;
        } else {
            //If not it will insert at tail
            newNode->next = head;
            tail->next = newNode;
            tail = newNode;
        }
        ++count;
    };

    // TODO: Return reference to head’s data
    T& front() {
        //Returns reference to the head's data, If the list is empty it will
        //print an error and returns to static so the program won't crash
        if (empty()) {
            cout << "Error! front() called on an empty list.\n";
            abort();
        }
        return head->data;
    };

    // TODO: Update head’s data
    void set_front(const T& value) {
        //Replaces the data that is stored in the head node
        if (empty()) {
            cout << "Error! set_front() called on an empty list.\n";
            return;
        }
        head->data = value;
    };

    // TODO: Remove head node safely
    void pop_front() {
        //It checks for 3 cases, if the list is empty it will do nothing,
        //if there is only one node it will delete it and reset the head/tail
        //to nullptr, if there are multiple nodes it will move head to next
        //and relink tail->next to the new head
        if (empty()) return;

        if (count == 1) {
            delete head;
            head = tail = nullptr;
            count = 0;
            return;
        }

        Node<T>* old = head;
        //Will pointer to the old head so it can delete it later
        head = head->next;
        tail->next = head;
        delete old;
        --count;
    };

    // TODO: Advance head and tail one step (rotate)
    void rotate() {
        //Makes the list behave like a circular queue, after rotation the second
        //node will become the new head, if it is empty or only one node
        //it will not rotate
        if (count <= 1) return;
        head = head->next;
        tail = tail->next;
    };

    // TODO: Clear all nodes
    void clear() {
        //It breaks the circle by setting tail->next = nullptr and deletes
        //the nodes in a lineear fashion to avoid creating infinite loops
        if (empty()) return;
        tail->next = nullptr;
        //Breaks the link

        Node<T>* cur=head;
        //Deletes the node one at a time
        while (cur) {
            Node<T>* next = cur->next;
            delete cur;
            cur = next;
        }

        head = tail = nullptr;
        count = 0;
    };

    // TODO: Display list once around (stop at head again)
    void display() const {
        //Will loop count times to avoid creating an infinite loop in the list
        if (empty()) {
            cout << "[] Empty list.\n";
            return;
        }

        cout << "[";
        const Node<T>* cur = head;
        for (int i=0;i<count;++i) {
            cout << cur->data;
            if (i+1 < count) cout << "->";
            cur = cur->next;
        }
        cout << "]\n";

    };

    // TODO: Split into two circular lists
    void splitIntoTwo(LinkedList<T>& first, LinkedList<T>& second) {
        //Divides the list into two smaller lists, the first list gets ceil(n/2) nodes,
        //and the second list gets floor(n/2) nodes, and after it splits the list becomes empty
        if (&first == this || &second == this || &first == &second) {
            //Prevents invalid splits
            cout << "Error! splitIntoT.\n";
            return;
        }

        first.clear();
        //Clears the lists destinations
        second.clear();

        if (empty()) return;
        //If there is nothing to split

        if (count == 1) {
            //If there is only one node it will just go into the first
            first.head = head;
            first.tail = tail;
            first.count = 1;
            first.tail->next = first.head;

            head = tail = nullptr;
            //Then it clears the list
            count = 0;
            return;
        }

        Node<T>* slow = head;
        //Uses slow and fast pointers to find the midpoint
        Node<T>* fast = head;

        while (fast->next != head && fast->next->next != head) {
            //Moves fast two steps then slow for one
            slow = slow->next;
            fast = fast->next->next;
        }

        Node<T>* head1 = head;
        //Creates the boundries between the two lists
        Node<T>* tail1 = slow;
        Node<T>* head2 = slow->next;
        Node<T>* tail2 = tail;

        int firstCount = (count + 1) / 2;
        //Computes the counts for both halves
        int secondCount = (count / 2);

        tail1->next = head1;
        //Closes both halves
        tail2->next = head2;

        first.head = head1;
        //Assigns halves to the lists
        first.tail = tail1;
        first.count = firstCount;

        second.head = head2;
        second.tail = tail2;
        second.count = secondCount;

        head = tail = nullptr;
        //Empties the original list
        count = 0;
    };

    // TODO: Merge another circular list into this one
    void mergeWith(LinkedList<T>& other) {
        //Merges another list to this one, links other end of list to this list,
        //both lists must be circular and after merging the two list the other list
        //is emptied
        if (&other == this) return;
        //Ignores invalid merges
        if (other.empty()) return;

        if (empty()) {
            //If this list is empty it will just uses the others data
            head = other.head;
            tail = other.tail;
            count = other.count;

            other.head = other.tail = nullptr;
            other.count = 0;
            return;
        }

        tail->next = other.head;
        //Links the lists together
        other.tail->next = head;

        tail = other.tail;
        //Updates tail and count
        count += other.count;

        other.head = other.tail = nullptr;
        //empties the other list
        other.count = 0;
    };
};

#endif
