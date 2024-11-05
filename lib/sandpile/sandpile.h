#pragma once

#include "lib/parser/parser.h"
#include "lib/string/string.h"
#include "lib/sandpile/linked_list.h"

struct ReallocDirection {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
};

struct Vertex {
    /*
    i means y coordinate
    j means x coordinate

    It's because in Decart's coordinates system the first coordinate is
    horizontal and the second one is vertical while in arrays they're swapped
    */
    int32_t i;
    int32_t j;
    uint64_t value;
};

struct TSVVertexes {
    Vertex left_up;
    Vertex right_down;
    LinkedList<Vertex> vertexes;
};

const size_t kReallocAddSize = 64;

class Field {
public:
    Field(size_t i_capacity, size_t j_capacity);
    ~Field();
    void ProcessSandpileSpilling();
    void SetVertex(Vertex v);
    bool IsStable() const;
    void WriteToBMP(String& path, uint64_t counter) const;

private:
    uint64_t** arr;
    size_t i_capacity;
    size_t j_capacity;
    bool is_stable;
    int32_t i_up;
    int32_t i_down;
    int32_t j_left;
    int32_t j_right;

    void Realloc(ReallocDirection directions);
    void Spill(int32_t i, int32_t j);
    ReallocDirection CalculateDirections(int32_t i_min, int32_t i_max,
                                         int32_t j_min, int32_t j_max) const;
};

void RunUtility(CommandLineArgs& args);
void RunEndlessSpilling(CommandLineArgs& args, Field& field);
void RunLimitedSpilling(CommandLineArgs& args, Field& field);

TSVVertexes ParseTSV(String& input_path);