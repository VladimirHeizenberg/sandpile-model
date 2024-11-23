#include "lib/bmp/bmp.h"
#include "sandpile.h"

Field::Field(size_t i_capacity, size_t j_capacity) {
    this->i_capacity = i_capacity;
    this->j_capacity = j_capacity;
    is_stable = false;
    arr = new uint64_t*[i_capacity];
    for (int32_t i = 0; i < i_capacity; i++) {
        arr[i] = new uint64_t[j_capacity];
    }
    for (int32_t i = 0; i < i_capacity; i++) {
        for (int32_t j = 0; j < j_capacity; j++) {
            arr[i][j] = 0;
        }
    }
    i_up = j_left = 0;
    i_down = i_capacity - 1;
    j_right = j_capacity - 1;
}

Field::~Field() {
    for (int32_t i = 0; i < i_capacity; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}

void Field::Realloc(ReallocDirection directions) {
    size_t i_capacity_old = i_capacity;
    size_t j_capacity_old = j_capacity;
    int32_t i_move = 0;
    int32_t j_move = 0;
    bool need_to_realloc = false;
    if (directions.up) {
        i_capacity += kReallocAddSize;
        i_move += kReallocAddSize;
        need_to_realloc |= true;

        i_up = kReallocAddSize - 1;
        i_down += kReallocAddSize;
    }
    if (directions.down) {
        i_capacity += kReallocAddSize;
        need_to_realloc |= true;

        i_down += 1;
    }
    if (directions.left) {
        j_capacity += kReallocAddSize;
        j_move += kReallocAddSize;
        need_to_realloc |= true;

        j_left = kReallocAddSize - 1;
        j_right += kReallocAddSize;
    }
    if (directions.right) {
        j_capacity += kReallocAddSize;
        need_to_realloc |= true;

        j_right += 1;
    }

    if (!need_to_realloc) {
        return;
    }
    uint64_t** new_arr = new uint64_t*[i_capacity];
    for (int32_t i = 0; i < i_capacity; i++) {
        new_arr[i] = new uint64_t[j_capacity];
        for (int j = 0; j < j_capacity; j++) {
            new_arr[i][j] = 0;
        }
    }
    for (int32_t i = 0; i < i_capacity_old; i++) {
        for (int32_t j = 0; j < j_capacity_old; j++) {
            new_arr[i + i_move][j + j_move] = arr[i][j];
        }
    }
    uint64_t** arr_to_be_deleted = arr;
    arr = new_arr;
    for (int32_t i = 0; i < i_capacity_old; i++) {
        delete[] arr_to_be_deleted[i];
    }
    delete[] arr_to_be_deleted;
}

void Field::Spill(int32_t i, int32_t j) {
    if (i < 0 || j < 0 || i >= i_capacity || j >= j_capacity) {
        throw std::out_of_range("Index out of range");
    }
    arr[i][j] -= 4;
    arr[i][j + 1]++;
    arr[i][j - 1]++;
    arr[i + 1][j]++;
    arr[i - 1][j]++;

    i_up = std::min(i_up, i - 1);
    i_down = std::max(i_down, i + 1);
    j_left = std::min(j_left, j - 1);
    j_right = std::max(j_right, j + 1);
}

void Field::ProcessSandpileSpilling() {
    is_stable = true;
    LinkedList<std::pair<int, int>> vertexes_to_be_spilled;
    int32_t i_min = std::numeric_limits<int16_t>::max();
    int32_t i_max = 0;
    int32_t j_min = std::numeric_limits<int16_t>::max();
    int32_t j_max = 0;
    for (int32_t i = i_up; i <= i_down; i++) {
        for (int32_t j = j_left; j <= j_right; j++) {
            if (arr[i][j] >= 4) {
                is_stable = false;
                vertexes_to_be_spilled.PushBack({i, j});
                i_min = std::min(i_min, i);
                i_max = std::max(i_max, i);
                j_min = std::min(j_min, j);
                j_max = std::max(j_max, j);
            }
        }
    }
    ReallocDirection directions = CalculateDirections(i_min, i_max, j_min, j_max);
    Realloc(directions);
    while (vertexes_to_be_spilled.Size() > 0) {
        auto [i, j] = vertexes_to_be_spilled.PopBack();
        if (directions.up) {
            i += kReallocAddSize;
        }
        if (directions.left) {
            j += kReallocAddSize;
        }
        Spill(i, j);
    }
}

ReallocDirection Field::CalculateDirections(int32_t i_min, int32_t i_max,
                                            int32_t j_min, int32_t j_max) const {
    ReallocDirection directions;
    if (i_min == 0) {
        directions.up = true;
    }
    if (j_min == 0) {
        directions.left = true;
    }
    if (i_max == i_capacity - 1) {
        directions.down = true;
    }
    if (j_max == j_capacity - 1) {
        directions.right = true;
    }
    return directions;
}

void Field::SetVertex(Vertex v) {
    arr[v.i][v.j] = v.value;
}

bool Field::IsStable() const {
    return is_stable;
}

void Field::WriteToBMP(String& path, uint64_t counter) const {
    BMPEncoder image(path.ToCharPtr(), counter,
                     arr, i_up, i_down,
                     j_left, j_right);
    image.SaveImage();
}
