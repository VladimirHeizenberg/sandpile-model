#include "bmp.h"

#include <filesystem>

#include "lib/string/string.h"

BMPEncoder::BMPEncoder(const char* output_path, uint64_t counter,
                       uint64_t** mas, int32_t i_up, int32_t i_down,
                       int32_t j_left, int32_t j_right) {
    std::filesystem::path path(output_path);
    path.append("picture_");
    path.concat(String(counter).ToCharPtr());
    path.concat(".bmp");  
    os.open(path, std::ios::binary);
    this->mas = mas;
    this->i_up = i_up;
    this->i_down = i_down;
    this->j_left = j_left;
    this->j_right = j_right;
    height = i_down - i_up + 1;
    width = j_right - j_left + 1;
    padding_bytes = static_cast<uint8_t>(4 - (width / 2 + width % 2) % 4) % 4;
    file_size = kBitMapFileHeaderSize + kBitMapInfoHeaderSize + kPaletteSize +
                static_cast<uint32_t>((width / 2 + width % 2) * height) +
                padding_bytes * height;
}

BMPEncoder::~BMPEncoder() {
    os.close();
}

void BMPEncoder::WriteHeader() {
    uint8_t palette[20] = {
        255, 255, 255, 0, // 0 - white
        0,   255, 255,   0, // 1 - green
        128, 0,   128, 0, // 2 - purple
        0,   255, 255, 0, // 3 - yellow
        0,   0,   0,   0, // >3 - black
    };

    /*BmpFileHeader*/
    os.put('B');
    os.put('M');
    Write4B(file_size);
    Write2B(0);
    Write2B(0);
    Write4B(
        kBitMapFileHeaderSize + 
        kBitMapInfoHeaderSize +
        kPaletteSize
    );

    /*BmpInfo*/
    Write4B(kBiSize);
    Write4B(width);
    Write4B(height);
    Write2B(kBiPlanes);
    Write2B(kBiBitCount);
    Write4B(kBiCompression);
    Write4B(0); // kBiSizeImage
    Write4B(0); // XPelsPerMeter
    Write4B(0); // YPelsPerMeter
    Write4B(5); // ClrUsed
    Write4B(5); //ClrImportant
    for (int i = 0; i < 20; i++) {
        os.put(palette[i]);
    }
}

void BMPEncoder::WritePixels() {
    for (int i = i_down; i >= i_up; i--) {
        uint8_t byte = 0;
        for (int j = j_left; j <= j_right; j++) {
            uint64_t current_element = mas[i][j];
            uint8_t shift = ((j - j_left) % 2 == 0) ? 4 : 0;
            if (current_element < 4) {
                byte |= static_cast<uint8_t>(current_element << shift);
            } else {
                byte |= 4 << shift;
            }
            if ((j - j_left) % 2 == 1) {
                os.put(byte);
                byte = 0;
            }
        }
        if (width % 2 == 1) {
            os.put(byte);
        }
        for (uint8_t k = 0; k < padding_bytes; k++) {
            os.put(0);
        }
    }
}

void BMPEncoder::SaveImage() {
    WriteHeader();
    WritePixels();
}

void BMPEncoder::Write2B(uint16_t num) {
    os.put(num & 0xFF);
    os.put((num >> 8) & 0xFF);
}

void BMPEncoder::Write4B(uint32_t num) {
    os.put(num & 0xFF);
    os.put((num >> 8) & 0xFF);
    os.put((num >> 16) & 0xFF);
    os.put((num >> 24) & 0xFF);
}
