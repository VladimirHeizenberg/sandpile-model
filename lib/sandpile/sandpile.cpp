#include "sandpile.h"

#include <iostream>
#include <fstream>

#include "../parser/parser.h"

void ReallocField(uint64_t** field) {

}

void Spill(uint64_t** field, FieldInfo field_info, int i, int j) {\

}

bool ProcessSandSpillIteration(uint64_t** field, FieldInfo field_info) {
    /*
    returns true if smth has fallen
    returns false otherwise
    */
    uint64_t** new_field = new uint64_t*[field_info.i_capacity];
    for (uint64_t i = 0; i < field_info.i_capacity; i++) {
        new_field[i] = new uint64_t[field_info.j_capacity];
    }
    for (int i = field_info.up_i; i < field_info.down_i; i++) {
        for (int j = field_info.left_j; j < field_info.right_j; j++) {
            if (field[i][j] > 4) {
                new_field[i][j] = field[i][j] - 4;
            }
        }
    }
}

void MainFunction(CommandLineArgs& args) {
    FieldInfo field_info;
    uint64_t** field = new uint64_t*[field_info.i_capacity];
    for (uint64_t i = 0; i < field_info.i_capacity; i++) {
        field[i] = new uint64_t[field_info.j_capacity];
    }
    ParseTSV(args, field, field_info);
    uint64_t iter = 0;
    while(iter < args.max_iter) {
        if (!ProcessSandSpillIteration(field, field_info)) {
            break;
        }
        iter++;
    }
}

void NormalizeCoordinates(int32_t& x, int32_t& y, FieldInfo& field_info) {

}

void ParseTSV(CommandLineArgs& args, uint64_t** field, FieldInfo& field_info) {
    std::ifstream fin(args.input_path.ToCharPtr());
    if (!fin.is_open()) {
        std::cout << "Couldn't open input file: " << args.input_path << std::endl;
        std::exit(1);
    }
    int32_t min_x = INT32_MAX;
    int32_t min_y = INT32_MAX;
    while (fin) {
        int32_t x, y;
        uint64_t value;
        fin >> x >> y >> value;
        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
        NormalizeCoordinates(x, y, field_info);
        field[x][y] = value;
    }
    std::cerr << "Finish reading of file";
    fin.close();
}