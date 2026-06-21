#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <iostream>
#include <string>
using namespace std;

template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val) : data(val), next(nullptr) {}
};

template <typename T>
struct DNode {
    T data;
    DNode* prev;
    DNode* next;
    DNode(T val) : data(val), prev(nullptr), next(nullptr) {}
};

template <typename T>
class SinglyLinkedList {
private:
    Node<T>* head;
    int size;
public:
    SinglyLinkedList() : head(nullptr), size(0) {}
    ~SinglyLinkedList();
    void insert(T val);
    void remove(T val);
    bool search(T val);
    void display();
    int getSize() { return size; }
    Node<T>* getHead() { return head; }
};

template <typename T>
class DoublyLinkedList {
private:
    DNode<T>* head;
    DNode<T>* tail;
    int size;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~DoublyLinkedList();
    void insertEnd(T val);
    void remove(T val);
    void display();
    int getSize() { return size; }
};

template <typename T>
class Stack {
private:
    Node<T>* top;
    int size;
public:
    Stack() : top(nullptr), size(0) {}
    ~Stack();
    void push(T val);
    T pop();
    T peek();

    bool isEmpty() { 
        return top == nullptr; 
    }

    int getSize() { 
        return size; 
    }
};

template <typename T>
class Queue {
private:
    Node<T>* front;
    Node<T>* rear;
    int size;
public:
    Queue() : front(nullptr), rear(nullptr), size(0) {}
    ~Queue();
    void enqueue(T val);
    T dequeue();
    bool isEmpty() { 
        return front == nullptr; 
    }

    int getSize() { 
        return size; 
    }
};

struct HashNode {
    string key;
    string value;
    HashNode* next;
    HashNode(string k, string v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
private:
    static const int TABLE_SIZE = 100;
    HashNode* table[TABLE_SIZE];
    int hashFunction(string key);
public:
    HashTable();
    ~HashTable();
    void insert(string key, string value);
    string search(string key);
    void remove(string key);
};

struct BSTNode {
    string key;
    int id;
    BSTNode* left;
    BSTNode* right;
    BSTNode(string k, int i) : key(k), id(i), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;
    BSTNode* insertHelper(BSTNode* node, string key, int id);
    void inorderHelper(BSTNode* node);
    BSTNode* searchHelper(BSTNode* node, string key);
public:
    BST() : root(nullptr) {}
    void insert(string key, int id);
    int search(string key);
    void inorder();
};

struct HeapNode {
    int id;
    int priority;
    string name;
};

class MaxHeap {
private:
    HeapNode* arr;
    int capacity;
    int size;
    void heapifyUp(int index);
    void heapifyDown(int index);
public:
    MaxHeap(int cap);
    ~MaxHeap();
    void insert(int id, int priority, string name);
    HeapNode extractMax();
    bool isEmpty() { 
        return size == 0; 
    }

    int getSize() { 
        return size; 
    }
};

#endif
