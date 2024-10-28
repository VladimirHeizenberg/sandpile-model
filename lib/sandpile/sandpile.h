#pragma once

#include "lib/parser/parser.h"

template<typename T>
class LinkedList {
private:
    struct Node {
        T value;
        Node* next;
        Node* prev;
        Node(T value);
    };
    Node* start;
    Node* tail;
    int32_t size;

public:
    LinkedList();
    ~LinkedList();
    void PushBack(T value);
    T PopBack();
    void Clear();
    int32_t Size();
};

template<typename T>
LinkedList<T>::Node::Node(T value) {
    this->value = value;
    this->prev = this->next = nullptr;
}

template<typename T>
LinkedList<T>::LinkedList() {
    start = tail = nullptr;
    size = 0;
}

template<typename T>
LinkedList<T>::~LinkedList() {
    Clear();
}

template<typename T>
void LinkedList<T>::PushBack(T value) {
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
T LinkedList<T>::PopBack() {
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
        PopBack();
    }
}

template<typename T>
int32_t LinkedList<T>::Size() {
    return size;
}

struct ReallocDirection {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
};

struct Vertex {
    int32_t i; // y
    int32_t j; // x
    uint64_t value;
};

struct TSVVertexes {
    Vertex left_up;
    Vertex right_down;
    LinkedList<Vertex> vertexes;
};

const size_t kReallocAddSize = 1;

class Field {
private:
    uint64_t** arr;
    size_t i_capacity;
    size_t j_capacity;

    void Realloc(ReallocDirection directions);
    void Spill(int32_t i, int32_t j);
    ReallocDirection CalculateDirections(int32_t i_min, int32_t i_max, int32_t j_min, int32_t j_max);
public:
    Field(size_t i_capacity, size_t j_capacity);
    ~Field();
    void ProcessSandpileSpilling();
    void SetVertex(Vertex v);
    void print();
};

void RunUtility(CommandLineArgs& args);

TSVVertexes ParseTSV(String& input_path);