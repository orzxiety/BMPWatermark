#include "watermark.h"

#include <cstddef>

namespace {

    std::uint8_t BlendChannel(std::uint8_t base, std::uint8_t mark, int alpha_percent) {
    const int mixed = base * (100 - alpha_percent) + mark * alpha_percent;
    return static_cast<std::uint8_t>((mixed + 50) / 100);
}

}  // namespace

Pixel BlendPixel(const Pixel& base, const Pixel& mark, int alpha_percent) {
    Pixel result{};
    result.blue = BlendChannel(base.blue, mark.blue, alpha_percent);
    result.green = BlendChannel(base.green, mark.green, alpha_percent);
    result.red = BlendChannel(base.red, mark.red, alpha_percent);
    return result;
}

WatermarkError ApplyWatermark(Bitmap& base, const Bitmap& mark, int alpha_percent) {
    if (alpha_percent < 0 || alpha_percent > 100) {
        return WatermarkError::kInvalidAlpha;
    }

    const int base_width = base.info_header.width;
    const int base_height = base.info_header.height;
    const int mark_width = mark.info_header.width;
    const int mark_height = mark.info_header.height;

    if (mark_width > base_width || mark_height > base_height) {
        return WatermarkError::kMarkTooLarge;
    }

    const int offset_x = base_width - mark_width;
    const int offset_y = 0;

    for (int my = 0; my < mark_height; ++my) {
        for (int mx = 0; mx < mark_width; ++mx) {
            const std::size_t base_index =
                static_cast<std::size_t>(offset_y + my) * base_width + (offset_x + mx);
            const std::size_t mark_index =
                static_cast<std::size_t>(my) * mark_width + mx;

            base.pixels[base_index] =
                BlendPixel(base.pixels[base_index], mark.pixels[mark_index], alpha_percent);
        }
    }

    return WatermarkError::kNone;
}