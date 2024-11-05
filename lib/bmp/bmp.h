#pragma once

#include <fstream>

const uint32_t kBitMapFileHeaderSize = 14;
const uint32_t kBitMapInfoHeaderSize = 40;
const uint32_t kPaletteSize = 20;

#pragma pack(push, 1)
struct BitMapFileHeader {
    uint16_t fileType{0x4D42}; // 'BM'
    uint32_t bfSize{0};
    uint16_t bfReserved1{0};
    uint16_t bfReserved2{0};
    uint32_t bfOffBits{
        kBitMapFileHeaderSize + 
        kBitMapInfoHeaderSize +
        kPaletteSize
    };
};
#pragma pack(pop)

#pragma pack(push, 1)
struct BitMapInfoHeader {
    uint32_t biSize{40};
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes{1};
    uint16_t biBitCount{4}; // 4 бита на пиксель
    uint32_t biCompression{0};
    uint32_t biSizeImage{0};
    int32_t biXPelsPerMeter{0};
    int32_t biYPelsPermeter{0};
    uint32_t biClrUsed{5}; // Количество используемых цветов
    uint32_t biClrImportant{0};
};
#pragma pack(pop)

struct BMPEncoder {
    void Write4B(uint32_t num);
    void Write2B(uint16_t num);
    void WriteHeader();
    void WritePixels(uint64_t** mas, int n, int m);
    void SaveImage(uint64_t** mas, int n, int m);

    BMPEncoder(const char* ip, uint16_t width, uint16_t height);

    std::ofstream os;
    uint32_t file_size;
    uint16_t width;
    uint16_t height;
    uint8_t padding_amount;
};
