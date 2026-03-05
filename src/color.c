#include "color.h"
#include <assert.h>
#include <math.h>

/* Плавный цвет в тепловой палитре (чёрный -> красный -> жёлтый -> белый) */
pixel_t color_smooth_heat(uint32_t iterations, uint32_t max_iterations)
{
	assert(max_iterations > 0);

	pixel_t color = { 0, 0, 0, 255 };

	if (iterations == max_iterations) {
		/* Чёрный цвет для точек внутри множества */
		return color;
	}

	/* Нормализуем итерации от 0 до 1 */
	double t = (double)iterations / (double)max_iterations;
	assert(t >= 0.0 && t <= 1.0);

	/* Создаём градиент: чёрный -> красный -> жёлтый -> белый */
	if (t < 0.25) {
		/* Чёрный -> красный */
		color.r = (uint8_t)(t * 4 * 255);
		color.g = 0;
		color.b = 0;
	} else if (t < 0.5) {
		/* Красный -> жёлтый */
		color.r = 255;
		color.g = (uint8_t)((t - 0.25) * 4 * 255);
		color.b = 0;
	} else if (t < 0.75) {
		/* Жёлтый -> белый */
		color.r = 255;
		color.g = 255;
		color.b = (uint8_t)((t - 0.5) * 4 * 255);
	} else {
		/* Белый */
		color.r = 255;
		color.g = 255;
		color.b = 255;
	}

	return color;
}

/* Плавный цвет в холодной палитре (чёрный -> синий -> голубой -> белый) */
pixel_t color_smooth_cool(uint32_t iterations, uint32_t max_iterations)
{
	assert(max_iterations > 0);

	pixel_t color = { 0, 0, 0, 255 };

	if (iterations == max_iterations) {
		return color;
	}

	double t = (double)iterations / (double)max_iterations;
	assert(t >= 0.0 && t <= 1.0);

	if (t < 0.33) {
		/* Чёрный -> синий */
		color.r = 0;
		color.g = 0;
		color.b = (uint8_t)(t * 3 * 255);
	} else if (t < 0.66) {
		/* Синий -> голубой */
		color.r = 0;
		color.g = (uint8_t)((t - 0.33) * 3 * 255);
		color.b = 255;
	} else {
		/* Голубой -> белый */
		color.r = (uint8_t)((t - 0.66) * 3 * 255);
		color.g = 255;
		color.b = 255;
	}

	return color;
}

/* Плавный цвет в радужной палитре */
pixel_t color_smooth_rainbow(uint32_t iterations, uint32_t max_iterations)
{
	assert(max_iterations > 0);

	pixel_t color = { 0, 0, 0, 255 };

	if (iterations == max_iterations) {
		return color;
	}

	double t = (double)iterations / (double)max_iterations;
	assert(t >= 0.0 && t <= 1.0);

	/* Используем HSV палитру, преобразованную в RGB */
	double hue = t * 360.0;  /* 0-360 градусов */
	double saturation = 1.0;
	double value = 1.0;

	double h = fmod(hue / 60.0, 6.0);
	double c = saturation * value;
	double x = c * (1.0 - fabs(fmod(h, 2.0) - 1.0));
	double m = value - c;

	double r_temp = 0.0, g_temp = 0.0, b_temp = 0.0;

	if (h < 1.0) {
		r_temp = c;
		g_temp = x;
		b_temp = 0.0;
	} else if (h < 2.0) {
		r_temp = x;
		g_temp = c;
		b_temp = 0.0;
	} else if (h < 3.0) {
		r_temp = 0.0;
		g_temp = c;
		b_temp = x;
	} else if (h < 4.0) {
		r_temp = 0.0;
		g_temp = x;
		b_temp = c;
	} else if (h < 5.0) {
		r_temp = x;
		g_temp = 0.0;
		b_temp = c;
	} else {
		r_temp = c;
		g_temp = 0.0;
		b_temp = x;
	}

	color.r = (uint8_t)((r_temp + m) * 255);
	color.g = (uint8_t)((g_temp + m) * 255);
	color.b = (uint8_t)((b_temp + m) * 255);

	return color;
}
