#pragma once

#include <cstdint>

#include "file_io.h"

enum class WatermarkError {
    kNone,
    kMarkTooLarge,
    kInvalidAlpha
};

Pixel BlendPixel(const Pixel& base, const Pixel& mark, int alpha_percent);

WatermarkError ApplyWatermark(Bitmap& base, const Bitmap& mark, int alpha_percent);