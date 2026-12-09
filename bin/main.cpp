#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../lib/file_io.h"
#include "../lib/watermark.h"

namespace {

constexpr int kDefaultAlphaPercent = 40;

struct Options {
    std::string base_path;
    std::string mark_path;
    std::string output_path;
    int alpha_percent = kDefaultAlphaPercent;
};

void PrintUsage(const char* program_name) {
    std::cerr << "Использование:\n"
              << "  " << program_name
              << " <основное.bmp> <водяной_знак.bmp> <результат.bmp> [прозрачность 0-100]\n"
              << "Пример:\n"
              << "  " << program_name << " photo.bmp logo.bmp output.bmp 40\n";
}
bool ParseArguments(int argc, char* argv[], Options& options) {
    if (argc < 4 || argc > 5) {
        return false;
    }

    options.base_path = argv[1];
    options.mark_path = argv[2];
    options.output_path = argv[3];

    if (argc == 5) {
        const std::string alpha_text = argv[4];
        try {
            std::size_t parsed_chars = 0;
            options.alpha_percent = std::stoi(alpha_text, &parsed_chars);
            if (parsed_chars != alpha_text.size()) {
                return false;
            }
        } catch (const std::exception&) {
            return false;
        }
    }

    return true;
}

bool LoadBitmap(const std::string& path, Bitmap& bitmap) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл '" << path << "'\n";
        return false;
    }

    switch (Read(file, bitmap)) {
        case ReadError::kNone:
            return true;
        case ReadError::kNotBmpFormat:
            std::cerr << "Ошибка: файл '" << path << "' не является BMP\n";
            return false;
        case ReadError::kInvalidData:
            std::cerr << "Ошибка: файл '" << path
                      << "' повреждён или не 24-битный BMP без сжатия\n";
            return false;
    }
    return false;
}

bool SaveBitmap(const std::string& path, Bitmap& bitmap) {
    std::ofstream file(path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл '" << path << "'\n";
        return false;
    }

    if (Write(file, bitmap) != WriteError::kNone) {
        std::cerr << "Ошибка: не удалось записать файл '" << path << "'\n";
        return false;
    }
    return true;
}

}  // namespace

int main(int argc, char* argv[]) {
    Options options;
    if (!ParseArguments(argc, argv, options)) {
        PrintUsage(argv[0]);
        return 1;
    }

    if (options.alpha_percent < 0 || options.alpha_percent > 100) {
        std::cerr << "Ошибка: прозрачность должна быть от 0 до 100\n";
        return 1;
    }

    Bitmap base;
    std::cout << "Загрузка основного изображения...\n";
    if (!LoadBitmap(options.base_path, base)) {
        return 1;
    }

    Bitmap mark;
    std::cout << "Загрузка водяного знака...\n";
    if (!LoadBitmap(options.mark_path, mark)) {
        return 1;
    }

    std::cout << "Наложение водяного знака (прозрачность " << options.alpha_percent << "%)...\n";
    switch (ApplyWatermark(base, mark, options.alpha_percent)) {
        case WatermarkError::kNone:
            break;
        case WatermarkError::kMarkTooLarge:
            std::cerr << "Ошибка: размеры водяного знака больше основного изображения\n";
            return 1;
        case WatermarkError::kInvalidAlpha:
            std::cerr << "Ошибка: прозрачность должна быть от 0 до 100\n";
            return 1;
    }

    std::cout << "Сохранение результата в '" << options.output_path << "'...\n";
    if (!SaveBitmap(options.output_path, base)) {
        return 1;
    }

    std::cout << "Готово.\n";
    return 0;
}