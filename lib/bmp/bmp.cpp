#include "bmp.h"

BMPEncoder::BMPEncoder(const char* ip, uint16_t width, uint16_t height) {
    os.open(ip, std::ios::binary);
    this->width = width;
    this->height = height;
    file_size = kBitMapFileHeaderSize + kBitMapInfoHeaderSize + kPaletteSize + (height * (width / 2));
}

void BMPEncoder::WriteHeader() {
    BitMapFileHeader header;
    header.bfSize = file_size;
    
    BitMapInfoHeader info_header;
    info_header.biHeight = height;
    info_header.biWidth = width;

    uint8_t palette[20] = {
        255, 255, 255, 0, // 0 - белый
        0,   255, 0,   0, // 1 - зелёный
        128, 0,   128, 0, // 2 - фиолетовый
        0,   255, 255, 0, // 3 - жёлтый
        0,   0,   0,   0, // >3 - чёрный
    };

    os.write(reinterpret_cast<char*>(&header), sizeof(header));
    os.write(reinterpret_cast<char*>(&info_header), sizeof(info_header));
    os.write(reinterpret_cast<char*>(palette), sizeof(palette));
}

void BMPEncoder::WritePixels(uint64_t** mas, int n, int m) {
    uint32_t counter = 0;
    size_t byte_string_size = static_cast<size_t>(width / 2 + width % 2 + padding_amount);
    uint8_t* byte_string = new uint8_t[byte_string_size];
    memset(byte_string, 0, byte_string_size);
    
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < m; j++) {
            uint64_t current_element = mas[i][j];
            uint8_t shift = (counter % 2 == 0) ? 4 : 0;
            if (current_element < 4) {
                byte_string[counter / 2] |= static_cast<uint8_t>(current_element << shift);
            } else {
                byte_string[counter / 2] |= 4 << shift;
            }
            counter++;
        }
        os.write(reinterpret_cast<char*>(byte_string),
                static_cast<ptrdiff_t>(byte_string_size));
        memset(byte_string, 0, byte_string_size);
        counter = 0;
    }

    delete[] byte_string;
}

void BMPEncoder::SaveImage(uint64_t** mas, int n, int m) {
    padding_amount = static_cast<uint8_t>(4 - (width / 2 + width % 2) % 4) % 4;
    file_size = kBitMapFileHeaderSize + kBitMapInfoHeaderSize + kPaletteSize +
      static_cast<uint32_t>((width / 2 + width % 2) * height) +
      padding_amount * height;

    WriteHeader();
    WritePixels(mas, n, m);
}
