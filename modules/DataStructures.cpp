#include "DataStructures.h"

template <typename T>
SinglyLinkedList<T>::~SinglyLinkedList() {
    Node<T>* curr = head;
    while (curr) {
        Node<T>* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

template <typename T>
void SinglyLinkedList<T>::insert(T val) {
    Node<T>* newNode = new Node<T>(val);
    if (!head) {
        head = newNode;
    } else {
        Node<T>* curr = head;
        while (curr->next) curr = curr->next;
        curr->next = newNode;
    }
    size++;
}

template <typename T>
void SinglyLinkedList<T>::remove(T val) {
    if (!head) return;
    if (head->data == val) {
        Node<T>* temp = head;
        head = head->next;
        delete temp;
        size--;
        return;
    }
    Node<T>* curr = head;
    while (curr->next && curr->next->data != val) {
        curr = curr->next;
    }
    if (curr->next) {
        Node<T>* temp = curr->next;
        curr->next = curr->next->next;
        delete temp;
        size--;
    }
}

template <typename T>
bool SinglyLinkedList<T>::search(T val) {
    Node<T>* curr = head;
    while (curr) {
        if (curr->data == val) return true;
        curr = curr->next;
    }
    return false;
}

template <typename T>
void SinglyLinkedList<T>::display() {
    Node<T>* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

template class SinglyLinkedList<int>;
template class SinglyLinkedList<string>;

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    DNode<T>* curr = head;
    while (curr) {
        DNode<T>* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

template <typename T>
void DoublyLinkedList<T>::insertEnd(T val) {
    DNode<T>* newNode = new DNode<T>(val);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

template <typename T>
void DoublyLinkedList<T>::remove(T val) {
    if (!head) return;
    DNode<T>* curr = head;
    while (curr && curr->data != val) {
        curr = curr->next;
    }
    if (!curr) return;
    if (curr->prev) curr->prev->next = curr->next;
    else head = curr->next;
    if (curr->next) curr->next->prev = curr->prev;
    else tail = curr->prev;
    delete curr;
    size--;
}

template <typename T>
void DoublyLinkedList<T>::display() {
    DNode<T>* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

template class DoublyLinkedList<string>;

template <typename T>
Stack<T>::~Stack() {
    while (top) {
        Node<T>* temp = top;
        top = top->next;
        delete temp;
    }
}

template <typename T>
void Stack<T>::push(T val) {
    Node<T>* newNode = new Node<T>(val);
    newNode->next = top;
    top = newNode;
    size++;
}

template <typename T>
T Stack<T>::pop() {
    if (isEmpty()) return T();
    Node<T>* temp = top;
    T val = top->data;
    top = top->next;
    delete temp;
    size--;
    return val;
}

template <typename T>
T Stack<T>::peek() {
    if (isEmpty()) return T();
    return top->data;
}

template class Stack<int>;
template class Stack<string>;

template <typename T>
Queue<T>::~Queue() {
    while (front) {
        Node<T>* temp = front;
        front = front->next;
        delete temp;
    }
}

template <typename T>
void Queue<T>::enqueue(T val) {
    Node<T>* newNode = new Node<T>(val);
    if (!rear) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

template <typename T>
T Queue<T>::dequeue() {
    if (isEmpty()) return T();
    Node<T>* temp = front;
    T val = front->data;
    front = front->next;
    if (!front) rear = nullptr;
    delete temp;
    size--;
    return val;
}

template class Queue<int>;
template class Queue<string>;

int HashTable::hashFunction(string key) {
    int hash = 0;
    for (char c : key) hash = (hash * 31 + c) % TABLE_SIZE;
    return hash;
}

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = table[i];
        while (curr) {
            HashNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
}

void HashTable::insert(string key, string value) {
    int index = hashFunction(key);
    HashNode* newNode = new HashNode(key, value);
    if (!table[index]) {
        table[index] = newNode;
    } else {
        HashNode* curr = table[index];
        while (curr) {
            if (curr->key == key) {
                curr->value = value;
                delete newNode;
                return;
            }
            if (!curr->next) break;
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

string HashTable::search(string key) {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    while (curr) {
        if (curr->key == key) return curr->value;
        curr = curr->next;
    }
    return "";
}

void HashTable::remove(string key) {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    HashNode* prev = nullptr;
    while (curr) {
        if (curr->key == key) {
            if (prev) prev->next = curr->next;
            else table[index] = curr->next;
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

BSTNode* BST::insertHelper(BSTNode* node, string key, int id) {
    if (!node) return new BSTNode(key, id);
    if (key < node->key) node->left = insertHelper(node->left, key, id);
    else if (key > node->key) node->right = insertHelper(node->right, key, id);
    return node;
}

void BST::insert(string key, int id) {
    root = insertHelper(root, key, id);
}

BSTNode* BST::searchHelper(BSTNode* node, string key) {
    if (!node || node->key == key) return node;
    if (key < node->key) return searchHelper(node->left, key);
    return searchHelper(node->right, key);
}

int BST::search(string key) {
    BSTNode* result = searchHelper(root, key);
    return result ? result->id : -1;
}

void BST::inorderHelper(BSTNode* node) {
    if (!node) return;
    inorderHelper(node->left);
    cout << node->key << " ";
    inorderHelper(node->right);
}

void BST::inorder() {
    inorderHelper(root);
    cout << endl;
}

MaxHeap::MaxHeap(int cap) : capacity(cap), size(0) {
    arr = new HeapNode[capacity];
}

MaxHeap::~MaxHeap() {
    delete[] arr;
}

void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (arr[index].priority > arr[parent].priority) {
            HeapNode temp = arr[index];
            arr[index] = arr[parent];
            arr[parent] = temp;
            index = parent;
        } else break;
    }
}

void MaxHeap::heapifyDown(int index) {
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        if (left < size && arr[left].priority > arr[largest].priority) largest = left;
        if (right < size && arr[right].priority > arr[largest].priority) largest = right;
        if (largest != index) {
            HeapNode temp = arr[index];
            arr[index] = arr[largest];
            arr[largest] = temp;
            index = largest;
        } else break;
    }
}

void MaxHeap::insert(int id, int priority, string name) {
    if (size >= capacity) return;
    arr[size].id = id;
    arr[size].priority = priority;
    arr[size].name = name;
    heapifyUp(size);
    size++;
}

HeapNode MaxHeap::extractMax() {
    if (isEmpty()) return {-1, -1, ""};
    HeapNode max = arr[0];
    arr[0] = arr[size - 1];
    size--;
    heapifyDown(0);
    return max;
}
