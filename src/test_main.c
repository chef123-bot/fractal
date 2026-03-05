#include "fractal.h"
#include "image.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Счётчик пройденных и провальных тестов */
static int tests_passed = 0;
static int tests_failed = 0;

/* Макрос для проверки условия в тестах */
#define TEST_ASSERT(condition, message)                                        \
	do {                                                                   \
		if (!(condition)) {                                             \
			fprintf(stderr, "TEST FAILED: %s\n", message);         \
			tests_failed++;                                        \
		} else {                                                       \
			tests_passed++;                                        \
		}                                                              \
	} while (0)

/* Тест инициализации параметров */
static void test_params_init(void)
{
	printf("Testing fractal_params_init_default...\n");

	fractal_params_t params;
	fractal_params_init_default(&params);

	TEST_ASSERT(params.width == 1024, "Width should be 1024");
	TEST_ASSERT(params.height == 768, "Height should be 768");
	TEST_ASSERT(params.max_iterations == 256, "Max iterations should be 256");
	TEST_ASSERT(params.zoom == 1.0, "Zoom should be 1.0");
	TEST_ASSERT(params.center_x == 0.0, "Center X should be 0.0");
	TEST_ASSERT(params.center_y == 0.0, "Center Y should be 0.0");
}

/* Тест итераций Мандельброта */
static void test_mandelbrot_iterate(void)
{
	printf("Testing fractal_mandelbrot_iterate...\n");

	/* Точка внутри множества (обычно требует максимум итераций) */
	uint32_t iter = fractal_mandelbrot_iterate(0.0, 0.0, 100);
	TEST_ASSERT(iter == 100, "Center (0,0) should be in Mandelbrot set");

	/* Точка вне множества (выходит быстро) */
	iter = fractal_mandelbrot_iterate(2.0, 2.0, 100);
	TEST_ASSERT(iter < 100, "Point (2,2) should be outside Mandelbrot set");

	/* Проверка положительности количества итераций */
	iter = fractal_mandelbrot_iterate(-0.5, 0.0, 50);
	TEST_ASSERT(iter > 0, "Iterations should be positive");
}

/* Тест итераций Жулии */
static void test_julia_iterate(void)
{
	printf("Testing fractal_julia_iterate...\n");

	uint32_t iter = fractal_julia_iterate(0.0, 0.0, -0.7, 0.27015, 100);
	TEST_ASSERT(iter <= 100, "Julia iterations should be within bounds");

	iter = fractal_julia_iterate(2.0, 2.0, -0.7, 0.27015, 100);
	TEST_ASSERT(iter < 100, "Far point should exit Julia set quickly");
}

/* Тест итераций Серпинского */
static void test_sierpinski_iterate(void)
{
	printf("Testing fractal_sierpinski_iterate...\n");

	uint32_t iter = fractal_sierpinski_iterate(0.5, 0.5, 10);
	TEST_ASSERT(iter <= 10, "Sierpinski iterations should be within bounds");

	iter = fractal_sierpinski_iterate(0.1, 0.1, 5);
	TEST_ASSERT(iter <= 5, "Sierpinski iterations should be valid");
}

/* Тест цветовых функций */
static void test_color_functions(void)
{
	printf("Testing color functions...\n");

	pixel_t color;

	/* Тест для 0 итераций */
	color = color_from_iterations(0, 100);
	TEST_ASSERT(color.a == 255, "Alpha should always be 255");

	/* Тест для максимума итераций */
	color = color_from_iterations(100, 100);
	TEST_ASSERT(color.r == 0 && color.g == 0 && color.b == 0,
		    "Max iterations should give black color");

	/* Тест для промежуточных значений */
	color = color_from_iterations(50, 100);
	TEST_ASSERT(color.a == 255, "Alpha should always be 255");
}

/* Тест рисования Мандельброта (малое разрешение) */
static void test_render_mandelbrot(void)
{
	printf("Testing fractal_render_mandelbrot...\n");

	fractal_params_t params;
	fractal_params_init_default(&params);
	params.width = 64;
	params.height = 48;
	params.max_iterations = 32;

	pixel_t *pixels = fractal_render_mandelbrot(&params);

	TEST_ASSERT(pixels != NULL, "Should allocate pixels");

	if (pixels != NULL) {
		/* Проверяем несколько пикселей */
		TEST_ASSERT(pixels[0].a == 255, "First pixel alpha should be 255");

		/* Свободный не должен вызвать segfault */
		image_free(pixels);
		TEST_ASSERT(1, "image_free should not crash");
	}
}

/* Тест рисования Жулии */
static void test_render_julia(void)
{
	printf("Testing fractal_render_julia...\n");

	fractal_params_t params;
	fractal_params_init_default(&params);
	params.width = 64;
	params.height = 48;
	params.max_iterations = 32;

	pixel_t *pixels = fractal_render_julia(&params);

	TEST_ASSERT(pixels != NULL, "Should allocate pixels");

	if (pixels != NULL) {
		image_free(pixels);
		TEST_ASSERT(1, "Julia rendering completed");
	}
}

/* Тест рисования Серпинского */
static void test_render_sierpinski(void)
{
	printf("Testing fractal_render_sierpinski...\n");

	fractal_params_t params;
	fractal_params_init_default(&params);
	params.width = 64;
	params.height = 64;
	params.max_iterations = 4;

	pixel_t *pixels = fractal_render_sierpinski(&params);

	TEST_ASSERT(pixels != NULL, "Should allocate pixels");

	if (pixels != NULL) {
		image_free(pixels);
		TEST_ASSERT(1, "Sierpinski rendering completed");
	}
}

int main(int argc __attribute__((unused)), char *argv[] __attribute__((unused)))
{
	printf("=== Fractal Tests ===\n\n");

	/* Запуск всех тестов */
	test_params_init();
	test_mandelbrot_iterate();
	test_julia_iterate();
	test_sierpinski_iterate();
	test_color_functions();
	test_render_mandelbrot();
	test_render_julia();
	test_render_sierpinski();

	/* Вывод результатов */
	printf("\n=== Test Results ===\n");
	printf("Passed: %d\n", tests_passed);
	printf("Failed: %d\n", tests_failed);

	if (tests_failed == 0) {
		printf("All tests passed!\n");
		return 0;
	} else {
		printf("Some tests failed!\n");
		return 1;
	}
}
