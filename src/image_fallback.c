#include "image.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifdef HAVE_PNG
#include <png.h>

/* Сохранение изображения в формате PNG */
bool image_save_png(const char *filename, const pixel_t *pixels,
		    int width, int height)
{
	assert(filename != NULL);
	assert(pixels != NULL);
	assert(width > 0 && width <= 8192);
	assert(height > 0 && height <= 8192);

	FILE *fp = fopen(filename, "wb");
	if (fp == NULL) {
		fprintf(stderr, "Error: cannot open file '%s' for writing\n",
			filename);
		return false;
	}

	/* Инициализация PNG структур */
	png_structp png =
		png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
	if (png == NULL) {
		fprintf(stderr, "Error: cannot create PNG write struct\n");
		fclose(fp);
		return false;
	}

	png_infop info = png_create_info_struct(png);
	if (info == NULL) {
		fprintf(stderr, "Error: cannot create PNG info struct\n");
		png_destroy_write_struct(&png, NULL);
		fclose(fp);
		return false;
	}

	/* Установка обработчика ошибок */
	if (setjmp(png_jmpbuf(png))) {
		fprintf(stderr, "Error: PNG error occurred during writing\n");
		png_destroy_write_struct(&png, &info);
		fclose(fp);
		return false;
	}

	/* Инициализация вывода */
	png_init_io(png, fp);

	/* Установка параметров изображения */
	png_set_IHDR(png, info, width, height, 8, PNG_COLOR_TYPE_RGBA,
		     PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT,
		     PNG_FILTER_TYPE_DEFAULT);

	png_write_info(png, info);

	/* Запись строк изображения */
	png_bytep *row_pointers = malloc(height * sizeof(png_bytep));
	if (row_pointers == NULL) {
		fprintf(stderr, "Error: cannot allocate memory for row pointers\n");
		png_destroy_write_struct(&png, &info);
		fclose(fp);
		return false;
	}

	for (int y = 0; y < height; y++) {
		row_pointers[y] = (png_bytep)(&pixels[y * width]);
	}

	png_write_image(png, row_pointers);
	png_write_end(png, NULL);

	/* Освобождение ресурсов */
	free(row_pointers);
	png_destroy_write_struct(&png, &info);
	fclose(fp);

	return true;
}

#else /* HAVE_PNG */

/* Простой формат PPM вместо PNG если PNG недоступен */
bool image_save_png(const char *filename, const pixel_t *pixels,
		    int width, int height)
{
	assert(filename != NULL);
	assert(pixels != NULL);
	assert(width > 0 && width <= 8192);
	assert(height > 0 && height <= 8192);

	/* Меняем расширение на .ppm */
	char ppm_filename[256];
	strncpy(ppm_filename, filename, sizeof(ppm_filename) - 5);
	ppm_filename[sizeof(ppm_filename) - 5] = '\0';
	strcat(ppm_filename, ".ppm");

	FILE *fp = fopen(ppm_filename, "wb");
	if (fp == NULL) {
		fprintf(stderr, "Error: cannot open file '%s' for writing\n",
			ppm_filename);
		return false;
	}

	/* Пишем PPM заголовок */
	fprintf(fp, "P6\n");
	fprintf(fp, "%d %d\n", width, height);
	fprintf(fp, "255\n");

	/* Пишем пиксели (RGB только, без альфа) */
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			const pixel_t *p = &pixels[y * width + x];
			fputc(p->r, fp);
			fputc(p->g, fp);
			fputc(p->b, fp);
		}
	}

	fclose(fp);
	fprintf(stdout, "Note: Saved as PPM instead of PNG: %s\n", ppm_filename);

	return true;
}

#endif /* HAVE_PNG */

/* Освобождение памяти изображения */
void image_free(pixel_t *pixels)
{
	if (pixels != NULL) {
		free(pixels);
	}
}
