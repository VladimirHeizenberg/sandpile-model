#include "sandpile.h"

template<typename T>
LinkedList<T>::Node::Node(T value) {
    this->value = value;
    this->prev = this->next = nullptr;
}

template<typename T>
LinkedList<T>::LinkedList() : start(nullptr), tail(nullptr), size(0) {}

template<typename T>
LinkedList<T>::~LinkedList() {
    Clear();
}

template<typename T>
void LinkedList<T>::Push(T value) {
    Node* element = new Node(value);
    size++;
    element->prev = tail;
    if (tail != nullptr)
        tail->next = element;
    if (start == nullptr) {
        start = element;
    }
    tail = element;
}

template<typename T>
T LinkedList<T>::Pop() {
    if (size == 0) {
        throw std::out_of_range("List is empty!");
    }
    size--;
    T value = tail->value;
    if (size == 0) {
        delete tail;
        start = tail = nullptr;
        return value;
    }
    Node* to_be_deleted = tail;
    tail = tail->prev;
    delete to_be_deleted;
    return value;
}

template<typename T>
void LinkedList<T>::Clear() {
    while (size > 0) {
        Pop();
    }
}

template<typename T>
int LinkedList<T>::Size() {
    return size;
}
