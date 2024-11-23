#include "sandpile.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <filesystem>

#include "lib/parser/parser.h"
#include "lib/bmp/bmp.h"

void RunUtility(CommandLineArgs& args) {
    TSVVertexes parsed = ParseTSV(args.input_path);
    int32_t i_capacity = abs(parsed.right_down.j - parsed.left_up.j) + 1;
    int32_t j_capacity = abs(parsed.right_down.i - parsed.left_up.i) + 1;
    Field field(i_capacity, j_capacity);
    while (parsed.vertexes.Size() > 0) {
        Vertex p = parsed.vertexes.PopBack();
        p.i -= parsed.left_up.i;
        p.j -= parsed.left_up.j;
        p.j = abs(p.j);
        std::swap(p.i, p.j);
        field.SetVertex(p);
    }

    if (!std::filesystem::exists(args.output_path.ToCharPtr())) {
        std::filesystem::create_directory(args.output_path.ToCharPtr());
    }

    if (args.endless) {
        RunEndlessSpilling(args, field);
    } else {
        RunLimitedSpilling(args, field);
    }
}

void RunEndlessSpilling(CommandLineArgs& args, Field& field) {
    uint64_t iteration = 0;
    uint64_t counter = 1;
    while (!field.IsStable()) {
        field.ProcessSandpileSpilling();
        iteration++;
        if (iteration % args.freq == 0) {
            field.WriteToBMP(args.output_path, counter);
            std::cout << "Picture #" << counter << " is ready!" << std::endl;
            counter++;
        }
    }
    field.WriteToBMP(args.output_path, counter);
    std::cout << "Picture #" << counter << " is ready!" << std::endl;
}

void RunLimitedSpilling(CommandLineArgs& args, Field& field) {
    uint64_t counter = 1;
    for (uint64_t i = 1; i <= args.max_iter; i++) {
        if (field.IsStable()) {
            break;
        }
        field.ProcessSandpileSpilling();
        if (i % args.freq == 0) {
            field.WriteToBMP(args.output_path, counter);
            std::cout << "Picture #" << counter << " is ready!" << std::endl;
            counter++;
        }
    }
    field.WriteToBMP(args.output_path, counter);
    std::cout << "Picture #" << counter << " is ready!" << std::endl;
}

TSVVertexes ParseTSV(String& input_path) {
    std::ifstream fin(input_path.ToCharPtr());
    if (!fin.is_open()) {
        std::cout << "Couldn't open input file: " << input_path << std::endl;
        std::exit(1);
    }
    int32_t min_x = std::numeric_limits<int32_t>::max();
    int32_t min_y = std::numeric_limits<int32_t>::max();
    int32_t max_x = std::numeric_limits<int32_t>::min();
    int32_t max_y = std::numeric_limits<int32_t>::min();
    TSVVertexes result;
    while (true) {
        int32_t x, y;
        uint64_t value;

        fin >> x;
        fin >> y;
        fin >> value;
        if (fin.fail()) {
            break;
        }

        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
        max_x = std::max(max_x, x);
        max_y = std::max(max_y, y);
        result.vertexes.PushBack({x, y, value});
    }
    result.left_up = {min_x, max_y};
    result.right_down = {max_x, min_y};
    std::cerr << "Finish reading of file" << std::endl;
    fin.close();
    return result;
}