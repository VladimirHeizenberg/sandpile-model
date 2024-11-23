#pragma once

#include <fstream>

const uint32_t kBitMapFileHeaderSize = 14;
const uint32_t kBitMapInfoHeaderSize = 40;
const uint32_t kPaletteSize = 20;
const uint32_t kBiSize = 40; // version 3.0
const uint16_t kBiPlanes = 1;
const uint16_t kBiBitCount = 4;
const uint32_t kBiCompression = 0;

class BMPEncoder {
public:
    void SaveImage();
    BMPEncoder(const char* output_path, uint64_t counter,
               uint64_t** mas, int32_t i_up, int32_t i_down,
               int32_t j_left, int32_t j_right);
    ~BMPEncoder();

private:
    void WriteHeader();
    void WritePixels();
    void Write2B(uint16_t num);
    void Write4B(uint32_t num);

    std::ofstream os;
    uint32_t file_size;
    uint64_t** mas;
    int32_t i_up;
    int32_t i_down;
    int32_t j_left;
    int32_t j_right;
    uint16_t width;
    uint16_t height;
    uint8_t padding_bytes;
};
