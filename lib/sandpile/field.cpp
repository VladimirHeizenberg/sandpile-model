#include "sandpile.h"

Field::Field(int i_capacity, int j_capacity) {
    this->i_capacity = i_capacity;
    this->j_capacity = j_capacity;
    arr = new uint64_t*[i_capacity];
    for (int i = 0; i < i_capacity; i++) {
        arr[i] = new uint64_t[j_capacity];
    }
    for (int i = 0; i < i_capacity; i++) {
        for (int j = 0; j < j_capacity; j++) {
            arr[i][j] = 0;
        }
    }
}

Field::~Field() {
    for (int i = 0; i < i_capacity; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}

void Field::Realloc(ReallocDirection directions) {
    int i_capacity_old = i_capacity;
    int j_capacity_old = j_capacity;
    int i_move = 0;
    int j_move = 0;
    bool need_to_realloc = false;
    if (directions.up) {
        i_capacity += 64;
        i_move += 64;
        need_to_realloc |= true;
    }
    if (directions.down) {
        i_capacity += 64;
        j_move += 64;
        need_to_realloc |= true;
    }
    if (directions.left) {
        j_capacity += 64;
        need_to_realloc |= true;
    }
    if (directions.right) {
        j_capacity += 64;
        need_to_realloc |= true;
    }

    if (!need_to_realloc) {
        return;
    }

    uint64_t** new_arr = new uint64_t*[i_capacity];
    for (int i = 0; i < i_capacity; i++) {
        new_arr[i] = new uint64_t[j_capacity];
    }
    for (int i = 0; i < i_capacity_old; i++) {
        for (int j = 0; j < j_capacity_old; j++) {
            new_arr[i + i_move][j + j_move] = arr[i][j];
        }
    }
    uint64_t** arr_to_be_deleted = arr;
    arr = new_arr;
    for (int i = 0; i < i_capacity_old; i++) {
        delete[] arr_to_be_deleted[i];
    }
    delete[] arr_to_be_deleted;
}

void Field::Spill(int i, int j) {
    if (i < 0 || j < 0 || i >= i_capacity || j >= j_capacity) {
        throw std::out_of_range("Index out of range");
    }
    arr[i][j] -= 4;
    arr[i][j + 1]++;
    arr[i][j - 1]++;
    arr[i + 1][j]++;
    arr[i - 1][j]++;
}

void Field::ProcessSandpileSpilling() {
    LinkedList<std::pair<int, int>> vertexes_to_be_spilled;
    int i_min = INT16_MAX;
    int i_max = 0;
    int j_min = INT16_MAX;
    int j_max = 0;
    for (int i = 0; i < i_capacity; i++) {
        for (int j = 0; j < j_capacity; j++) {
            if (arr[i][j] >= 4) {
                vertexes_to_be_spilled.PushBack({i, j});
                i_min = std::min(i_min, i);
                i_max = std::max(i_max, i);
                j_min = std::min(j_min, j);
                j_max = std::max(j_max, j);
            }
        }
    }
    Realloc(CalculateDirections(i_min, i_max, j_min, j_max));
    while (vertexes_to_be_spilled.Size() > 0) {
        auto [i, j] = vertexes_to_be_spilled.PopBack();
        Spill(i, j);
    }
}

ReallocDirection Field::CalculateDirections(int i_min, int i_max, int j_min, int j_max) {
    ReallocDirection directions;
    if (i_min == 0) {
        directions.up = true;
    }
    if (j_min == 0) {
        directions.left = true;
    }
    if (i_max == i_capacity) {
        directions.right = true;
    }
    if (j_max == j_capacity) {
        directions.down = true;
    }
    return directions;
}

void Field::SetVertex(Vertex v) {
    arr[v.i][v.j] = v.value;
}

void Field::print() {
    for (int i = 0; i < i_capacity; i++) {
        for (int j = 0; j < j_capacity; j++) {
            std::cout << arr[i][j] << " ";
        }
        std::cout << std::endl;
    }
}