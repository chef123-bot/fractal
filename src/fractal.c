#include "fractal.h"
#include "color.h"
#include <assert.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

/* Инициализация параметров по умолчанию */
void fractal_params_init_default(fractal_params_t *params)
{
	assert(params != NULL);

	params->width = 1024;
	params->height = 768;
	params->max_iterations = 256;
	params->zoom = 1.0;
	params->center_x = 0.0;
	params->center_y = 0.0;
	params->julia_real = -0.7;
	params->julia_imag = 0.27015;
}

/* Проверка валидности параметров */
static bool fractal_params_valid(const fractal_params_t *params)
{
	assert(params != NULL);

	return params->width > 0 && params->width <= 8192 &&
	       params->height > 0 && params->height <= 8192 &&
	       params->max_iterations > 0 && params->max_iterations <= 10000 &&
	       params->zoom > 0.0 && params->zoom <= 1e10;
}

/* Итерации для множества Мандельброта */
uint32_t fractal_mandelbrot_iterate(double real, double imag, int max_iter)
{
	assert(max_iter > 0);

	double zr = 0.0;
	double zi = 0.0;
	double cr = real;
	double ci = imag;

	for (int i = 0; i < max_iter; i++) {
		/* Проверяем, вышли ли мы за границы |z| > 2 */
		if (zr * zr + zi * zi > 4.0) {
			return i;
		}

		/* z = z^2 + c */
		double zr_temp = zr * zr - zi * zi + cr;
		zi = 2.0 * zr * zi + ci;
		zr = zr_temp;
	}

	return max_iter;
}

/* Итерации для множества Жулия */
uint32_t fractal_julia_iterate(double real, double imag, double c_real,
				double c_imag, int max_iter)
{
	assert(max_iter > 0);

	double zr = real;
	double zi = imag;

	for (int i = 0; i < max_iter; i++) {
		if (zr * zr + zi * zi > 4.0) {
			return i;
		}

		double zr_temp = zr * zr - zi * zi + c_real;
		zi = 2.0 * zr * zi + c_imag;
		zr = zr_temp;
	}

	return max_iter;
}

/* Итерации для ковра Серпинского */
uint32_t fractal_sierpinski_iterate(double x, double y, int max_iter)
{
	assert(max_iter > 0);

	int count = 0;

	for (int i = 0; i < max_iter; i++) {
		/* Проверяем координаты по системе троичных координат */
		double tx = x;
		double ty = y;

		for (int j = 0; j < 10; j++) {
			tx *= 3.0;
			ty *= 3.0;

			int ix = (int)tx;
			int iy = (int)ty;

			/* Центральный квадрат исключён из фрактала */
			if (ix == 1 && iy == 1) {
				return i;
			}

			tx -= ix;
			ty -= iy;
		}

		count++;
	}

	return count;
}

/* Рисование множества Мандельброта */
pixel_t *fractal_render_mandelbrot(const fractal_params_t *params)
{
	assert(params != NULL);
	assert(fractal_params_valid(params));

	pixel_t *pixels = malloc(params->width * params->height * sizeof(pixel_t));
	assert(pixels != NULL);

	double scale_x = 3.5 / (params->zoom * params->width);
	double scale_y = 2.5 / (params->zoom * params->height);

	for (int y = 0; y < params->height; y++) {
		for (int x = 0; x < params->width; x++) {
			/* Преобразуем пиксельные координаты в комплексные */
			double real = params->center_x - 1.75 + x * scale_x;
			double imag = params->center_y - 1.25 + y * scale_y;

			uint32_t iterations = fractal_mandelbrot_iterate(
				real, imag, params->max_iterations);

			int idx = y * params->width + x;
			pixels[idx] = color_smooth_heat(iterations,
							params->max_iterations);
		}
	}

	return pixels;
}

/* Рисование множества Жулия */
pixel_t *fractal_render_julia(const fractal_params_t *params)
{
	assert(params != NULL);
	assert(fractal_params_valid(params));

	pixel_t *pixels = malloc(params->width * params->height * sizeof(pixel_t));
	assert(pixels != NULL);

	double scale_x = 4.0 / (params->zoom * params->width);
	double scale_y = 4.0 / (params->zoom * params->height);

	for (int y = 0; y < params->height; y++) {
		for (int x = 0; x < params->width; x++) {
			double real = params->center_x - 2.0 + x * scale_x;
			double imag = params->center_y - 2.0 + y * scale_y;

			uint32_t iterations = fractal_julia_iterate(
				real, imag, params->julia_real, params->julia_imag,
				params->max_iterations);

			int idx = y * params->width + x;
			pixels[idx] = color_smooth_cool(iterations,
							params->max_iterations);
		}
	}

	return pixels;
}

/* Рисование ковра Серпинского */
pixel_t *fractal_render_sierpinski(const fractal_params_t *params)
{
	assert(params != NULL);
	assert(fractal_params_valid(params));

	pixel_t *pixels = malloc(params->width * params->height * sizeof(pixel_t));
	assert(pixels != NULL);

	double scale = 1.0 / params->zoom;

	for (int y = 0; y < params->height; y++) {
		for (int x = 0; x < params->width; x++) {
			double norm_x = (double)x / params->width;
			double norm_y = (double)y / params->height;

			uint32_t iterations = fractal_sierpinski_iterate(
				norm_x * scale, norm_y * scale, params->max_iterations);

			int idx = y * params->width + x;
			pixels[idx] = color_smooth_rainbow(iterations,
							   params->max_iterations);
		}
	}

	return pixels;
}

/* Преобразование количества итераций в цвет */
pixel_t color_from_iterations(uint32_t iterations, uint32_t max_iterations)
{
	assert(max_iterations > 0);

	return color_smooth_heat(iterations, max_iterations);
}
