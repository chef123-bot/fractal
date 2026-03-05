#ifndef COLOR_H
#define COLOR_H

#include "fractal.h"

/* Функции для генерации цветов на основе итераций */
pixel_t color_smooth_heat(uint32_t iterations, uint32_t max_iterations);
pixel_t color_smooth_cool(uint32_t iterations, uint32_t max_iterations);
pixel_t color_smooth_rainbow(uint32_t iterations, uint32_t max_iterations);

#endif /* COLOR_H */
