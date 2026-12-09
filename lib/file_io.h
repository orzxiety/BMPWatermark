#pragma once
#include <fstream>
#include <vector>
#include <cstdint>

constexpr std::uint32_t kPixelsOffset = 54;

enum class ReadError {
    kNone,
    kNotBmpFormat,
    kInvalidData
};

enum class WriteError {
    kNone,
    kWriteFailed
};

struct BitmapInfoHeader {
    std::uint32_t size;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t planes = 1;
    std::uint16_t bits_per_pixel = 24;
    std::uint32_t compression = 0;
    std::uint32_t size_image;
    std::int32_t x_pels_per_meter;
    std::int32_t y_pels_per_meter;
    std::uint32_t clr_used;
    std::uint32_t clr_important;
};

struct Pixel {
    std::uint8_t blue;
    std::uint8_t green;
    std::uint8_t red;
};

struct Bitmap {
    std::uint32_t file_size;
    BitmapInfoHeader info_header;
    std::vector<Pixel> pixels;
};

ReadError Read(std::ifstream& file, Bitmap& out);
WriteError Write(std::ofstream& file, Bitmap& in);

static_assert(sizeof(BitmapInfoHeader) == 40);
static_assert(sizeof(Pixel) == 3);

ReadError Read(std::ifstream& file, Bitmap& out);
WriteError Write(std::ofstream& file, Bitmap& in);
