#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

#include "file_io.h"
#include "watermark.h"

namespace {

Bitmap MakeSolidBitmap(int width, int height, Pixel color) {
    Bitmap bitmap{};
    bitmap.info_header.width = width;
    bitmap.info_header.height = height;
    bitmap.pixels.assign(static_cast<std::size_t>(width) * height, color);
    return bitmap;
}

void TestBlendPixelBoundaries() {
    const Pixel base{10, 20, 30};
    const Pixel mark{200, 100, 50};

    const Pixel same_as_base = BlendPixel(base, mark, 0);
    assert(same_as_base.blue == 10 && same_as_base.green == 20 && same_as_base.red == 30);

    const Pixel same_as_mark = BlendPixel(base, mark, 100);
    assert(same_as_mark.blue == 200 && same_as_mark.green == 100 && same_as_mark.red == 50);
}

void TestBlendPixelHalf() {
    const Pixel black{0, 0, 0};
    const Pixel white{255, 255, 255};
    const Pixel gray = BlendPixel(black, white, 50);
    assert(gray.blue == 128 && gray.green == 128 && gray.red == 128);
}

void TestBlendPixelNoOverflow() {
    const Pixel white{255, 255, 255};
    const Pixel result = BlendPixel(white, white, 40);
    assert(result.blue == 255 && result.green == 255 && result.red == 255);
}

void TestOverlayBottomRight() {
    Bitmap base = MakeSolidBitmap(4, 4, Pixel{255, 255, 255});
    const Bitmap mark = MakeSolidBitmap(2, 2, Pixel{0, 0, 0});

    assert(ApplyWatermark(base, mark, 50) == WatermarkError::kNone);

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            const Pixel& p = base.pixels[static_cast<std::size_t>(row) * 4 + col];
            const bool in_mark_area = row < 2 && col >= 2;
            if (in_mark_area) {
                assert(p.red == 128 && p.green == 128 && p.blue == 128);
            } else {
                assert(p.red == 255 && p.green == 255 && p.blue == 255);
            }
        }
    }
}

void TestMarkTooLarge() {
    Bitmap base = MakeSolidBitmap(2, 2, Pixel{0, 0, 0});
    const Bitmap mark = MakeSolidBitmap(3, 3, Pixel{255, 255, 255});
    assert(ApplyWatermark(base, mark, 50) == WatermarkError::kMarkTooLarge);
}

void TestInvalidAlpha() {
    Bitmap base = MakeSolidBitmap(2, 2, Pixel{0, 0, 0});
    const Bitmap mark = MakeSolidBitmap(1, 1, Pixel{255, 255, 255});
    assert(ApplyWatermark(base, mark, -1) == WatermarkError::kInvalidAlpha);
    assert(ApplyWatermark(base, mark, 101) == WatermarkError::kInvalidAlpha);
}

}  // namespace

int main() {
    TestBlendPixelBoundaries();
    TestBlendPixelHalf();
    TestBlendPixelNoOverflow();
    TestOverlayBottomRight();
    TestMarkTooLarge();
    TestInvalidAlpha();

    std::cout << "Все тесты пройдены\n";
    return 0;
}