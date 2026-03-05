#ifndef FRACTAL_H
#define FRACTAL_H

#include <stdint.h>
#include <stdbool.h>

/* Типы фракталов */
typedef enum {
	FRACTAL_MANDELBROT,
	FRACTAL_JULIA,
	FRACTAL_SIERPINSKI,
	FRACTAL_TYPES_COUNT
} fractal_type_t;

/* Параметры для рисования фракталов */
typedef struct {
	int width;
	int height;
	int max_iterations;
	double zoom;
	double center_x;
	double center_y;
	/* Для фракталов Julia */
	double julia_real;
	double julia_imag;
} fractal_params_t;

/* Структура для хранения пикселя */
typedef struct {
	uint8_t r;
	uint8_t g;
	uint8_t b;
	uint8_t a;
} pixel_t;

/* Функции для генерации фракталов */
uint32_t fractal_mandelbrot_iterate(double real, double imag, int max_iter);
uint32_t fractal_julia_iterate(double real, double imag, double c_real,
				double c_imag, int max_iter);
uint32_t fractal_sierpinski_iterate(double x, double y, int max_iter);

/* Функции для рисования фракталов */
pixel_t *fractal_render_mandelbrot(const fractal_params_t *params);
pixel_t *fractal_render_julia(const fractal_params_t *params);
pixel_t *fractal_render_sierpinski(const fractal_params_t *params);

/* Вспомогательные функции */
pixel_t color_from_iterations(uint32_t iterations, uint32_t max_iterations);
void fractal_params_init_default(fractal_params_t *params);

#endif /* FRACTAL_H */
