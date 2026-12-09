#include "file_io.h"

ReadError Read(std::ifstream& file, Bitmap& out) {
    std::uint16_t signature = 0;
    std::uint32_t file_size = 0;
    std::uint32_t pixels_offset = 0;
    BitmapInfoHeader info{};

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(&signature), sizeof(signature));

    if (!file || signature != 0x4D42) {
        return ReadError::kNotBmpFormat;
    }

    file.read(reinterpret_cast<char*>(&file_size), sizeof(file_size));
    file.seekg(10, std::ios::beg);
    file.read(reinterpret_cast<char*>(&pixels_offset), sizeof(pixels_offset));
    file.read(reinterpret_cast<char*>(&info), sizeof(info));

    if (!file || pixels_offset < kPixelsOffset || info.size != 40 || 
        info.planes != 1 || info.bits_per_pixel != 24 || 
        info.compression != 0 || info.width <= 0 || 
        info.height == 0 || info.height == INT32_MIN) {
        return ReadError::kInvalidData;
    }
    
    const std::int32_t width = info.width;
    const std::int32_t height = info.height < 0 ? -info.height : info.height;

    const std::uint64_t row_size = static_cast<std::uint64_t>(width) * sizeof(Pixel);
    const std::uint32_t padding = (4 - row_size % 4) % 4;

    const std::uint64_t data_end = pixels_offset + (row_size + padding) * height;

    file.seekg(0, std::ios::end);
    const std::streamoff actual_file_size = file.tellg();

    if (!file || actual_file_size < 0 || data_end > static_cast<std::uint64_t>(actual_file_size)) {
        return ReadError::kInvalidData;
    }

    out.file_size = file_size;
    out.info_header = info;
    out.info_header.height = height;
    out.pixels.resize(static_cast<std::uint64_t>(width) * height);
    
    file.seekg(pixels_offset, std::ios::beg);

    for (std::int32_t y = 0; y < height; ++y) {
        const std::int32_t row = info.height < 0 ? height - y - 1 : y;

        const std::uint64_t index = static_cast<std::uint64_t>(row) * width;

        file.read(
            reinterpret_cast<char*>(&out.pixels[index]),
            static_cast<std::streamsize>(row_size)
        );

        file.ignore(padding);

        if (!file) {
            return ReadError::kInvalidData;
        }
    }

    return ReadError::kNone;
}

WriteError Write(std::ofstream& file, Bitmap& in) {
    const std::uint16_t reserved = 0;

    const std::int32_t width = in.info_header.width;
    const std::int32_t height = in.info_header.height;

    const std::uint64_t row_size = static_cast<std::uint64_t>(width) * sizeof(Pixel);
    const std::uint32_t padding = (4 - row_size % 4) % 4;

    file.seekp(0, std::ios::beg);
    file.write("BM", 2);
    file.write(reinterpret_cast<const char*>(&in.file_size), sizeof(in.file_size));
    file.write(reinterpret_cast<const char*>(&reserved), sizeof(reserved));
    file.write(reinterpret_cast<const char*>(&reserved), sizeof(reserved));
    file.write(reinterpret_cast<const char*>(&kPixelsOffset), sizeof(kPixelsOffset));
    file.write(reinterpret_cast<const char*>(&in.info_header), sizeof(in.info_header));

    const char padding_bytes[3]{};

    for (std::int32_t y = 0; y < height; ++y) {
        const std::uint64_t index = static_cast<std::uint64_t>(y) * width;

        file.write(
            reinterpret_cast<const char*>(&in.pixels[index]),
            static_cast<std::streamsize>(row_size)
        );

        file.write(padding_bytes, padding);
    }

    return file ? WriteError::kNone : WriteError::kWriteFailed;
}
