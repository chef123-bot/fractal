#include "fractal.h"
#include "image.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Структура для параметров фрактала с метаданными */
typedef struct {
	fractal_type_t type;
	const char *name;
	const char *filename;
	fractal_params_t params;
} fractal_config_t;

/* Функция для рисования фрактала и сохранения его в файл */
static bool render_and_save(const fractal_config_t *config)
{
	assert(config != NULL);

	printf("Rendering %s (%dx%d, %d iterations)...\n", config->name,
	       config->params.width, config->params.height,
	       config->params.max_iterations);

	pixel_t *pixels = NULL;

	switch (config->type) {
	case FRACTAL_MANDELBROT:
		pixels = fractal_render_mandelbrot(&config->params);
		break;
	case FRACTAL_JULIA:
		pixels = fractal_render_julia(&config->params);
		break;
	case FRACTAL_SIERPINSKI:
		pixels = fractal_render_sierpinski(&config->params);
		break;
	default:
		fprintf(stderr, "Error: unknown fractal type %d\n", config->type);
		return false;
	}

	if (pixels == NULL) {
		fprintf(stderr, "Error: failed to render %s\n", config->name);
		return false;
	}

	/* Сохранение в PNG */
	if (!image_save_png(config->filename, pixels, config->params.width,
			    config->params.height)) {
		fprintf(stderr, "Error: failed to save %s to %s\n",
			config->name, config->filename);
		image_free(pixels);
		return false;
	}

	printf("Successfully saved %s to %s\n", config->name, config->filename);

	image_free(pixels);
	return true;
}

int main(int argc, char *argv[])
{
	printf("Fractal Renderer v1.0\n");
	printf("Compiled on %s at %s\n", __DATE__, __TIME__);

	/* Создаём конфигурации фракталов */
	fractal_config_t configs[3];

	/* Мандельброт */
	fractal_params_init_default(&configs[0].params);
	configs[0].type = FRACTAL_MANDELBROT;
	configs[0].name = "Mandelbrot Set";
	configs[0].filename = "mandelbrot.png";
	configs[0].params.width = 1920;
	configs[0].params.height = 1440;
	configs[0].params.max_iterations = 256;
	configs[0].params.zoom = 1.0;

	/* Жулия */
	fractal_params_init_default(&configs[1].params);
	configs[1].type = FRACTAL_JULIA;
	configs[1].name = "Julia Set";
	configs[1].filename = "julia.png";
	configs[1].params.width = 1920;
	configs[1].params.height = 1440;
	configs[1].params.max_iterations = 256;
	configs[1].params.zoom = 1.0;
	configs[1].params.julia_real = -0.7;
	configs[1].params.julia_imag = 0.27015;

	/* Ковёр Серпинского */
	fractal_params_init_default(&configs[2].params);
	configs[2].type = FRACTAL_SIERPINSKI;
	configs[2].name = "Sierpinski Carpet";
	configs[2].filename = "sierpinski.png";
	configs[2].params.width = 1024;
	configs[2].params.height = 1024;
	configs[2].params.max_iterations = 8;
	configs[2].params.zoom = 1.0;

	/* Обработка аргументов командной строки */
	if (argc > 1) {
		if (strcmp(argv[1], "-s") == 0 || strcmp(argv[1], "--small") == 0) {
			printf("Using small resolution for testing\n");
			for (int i = 0; i < 3; i++) {
				configs[i].params.width = 512;
				configs[i].params.height = 384;
				configs[i].params.max_iterations = 128;
			}
		} else if (strcmp(argv[1], "-h") == 0 ||
			   strcmp(argv[1], "--help") == 0) {
			printf("Usage: %s [options]\n", argv[0]);
			printf("  -h, --help      Show this help message\n");
			printf("  -s, --small     Use small resolution (512x384)\n");
			printf("  -t, --test      Run in test mode (small size)\n");
			return 0;
		} else if (strcmp(argv[1], "-t") == 0 ||
			   strcmp(argv[1], "--test") == 0) {
			printf("Running in test mode\n");
			for (int i = 0; i < 3; i++) {
				configs[i].params.width = 256;
				configs[i].params.height = 192;
				configs[i].params.max_iterations = 64;
			}
		}
	}

	/* Рисуем все фракталы */
	int success_count = 0;
	for (int i = 0; i < 3; i++) {
		if (render_and_save(&configs[i])) {
			success_count++;
		}
	}

	printf("\n=== Results ===\n");
	printf("Successfully rendered: %d/%d fractals\n", success_count, 3);

	if (success_count == 3) {
		printf("All fractals rendered successfully!\n");
		return 0;
	} else {
		fprintf(stderr, "Some fractals failed to render\n");
		return 1;
	}
}
