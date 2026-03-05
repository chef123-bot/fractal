#ifndef IMAGE_H
#define IMAGE_H

#include "fractal.h"

/* Функция для сохранения изображения в PNG */
bool image_save_png(const char *filename, const pixel_t *pixels,
		    int width, int height);

/* Функция для освобождения памяти изображения */
void image_free(pixel_t *pixels);

#endif /* IMAGE_H */
