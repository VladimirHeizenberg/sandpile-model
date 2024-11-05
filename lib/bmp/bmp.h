#pragma once

#include <fstream>

const uint32_t kBitMapFileHeaderSize = 14;
const uint32_t kBitMapInfoHeaderSize = 40;
const uint32_t kPaletteSize = 20;
const uint32_t kBiSize = 40; // version 3.0
const uint16_t kBiPlanes = 1;
const uint16_t kBiBitCount = 4;
const uint32_t kBiCompression = 0;


struct BMPEncoder {
    void WriteHeader();
    void WritePixels(uint64_t** mas, int n, int m);
    void SaveImage(uint64_t** mas, int n, int m);
    void Write2B(uint16_t num);
    void Write4B(uint32_t num);

    BMPEncoder(const char* output_path, uint64_t counter, uint16_t width, uint16_t height);
    ~BMPEncoder();

    std::ofstream os;
    uint32_t file_size;
    uint16_t width;
    uint16_t height;
    uint8_t padding_amount;
};
