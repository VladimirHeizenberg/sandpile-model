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
    int size;

public:
    LinkedList();
    ~LinkedList();
    void Push(T value);
    T Pop();
    void Clear();
    int Size();
};

struct FieldInfo {
    uint64_t i_capacity; // i = raw
    uint64_t j_capacity; // j = column
    uint64_t zero_i; // point (0, 0)
    uint64_t zero_j;
    uint64_t left_j;
    uint64_t right_j;
    uint64_t up_i;
    uint64_t down_i;

    FieldInfo() {
        i_capacity = 128;
        j_capacity = 128;
        zero_i = zero_j = 64;
    }
};

void ParseTSV(CommandLineArgs& args, uint64_t** field, FieldInfo& field_info);

void MainFunction(CommandLineArgs& args);