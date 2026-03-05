# Makefile для проекта Fractals
# Стиль: Linux kernel coding style

CC ?= gcc
CFLAGS = -Wall -Wextra -Werror -O2 -std=c99 -DDEBUG_ENABLED
DEBUGFLAGS = -g -O0 -DDEBUG_ENABLED
SRCDIR = src
OBJDIR = obj
TESTDIR = obj/test

# Проверяем наличие libpng
HAVE_PNG := $(shell pkg-config --exists libpng 2>/dev/null && echo yes || echo no)

ifeq ($(HAVE_PNG),yes)
CFLAGS += -DHAVE_PNG
LIBS = -lpng -lz -lm
IMAGE_SRC = $(SRCDIR)/image.c
else
LIBS = -lm
IMAGE_SRC = $(SRCDIR)/image_fallback.c
endif

# Исходные файлы
SOURCES = $(SRCDIR)/fractal.c $(IMAGE_SRC) $(SRCDIR)/color.c
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

MAIN_SRC = $(SRCDIR)/main.c
MAIN_OBJ = $(OBJDIR)/main.o
MAIN_BIN = fractals

TEST_SRC = $(SRCDIR)/test_main.c
TEST_OBJ = $(TESTDIR)/test_main.o
TEST_BIN = fractal_tests

.PHONY: all clean debug release help test install

# По умолчанию
all: $(MAIN_BIN) $(TEST_BIN)

# Справка
help:
	@echo "Fractal Renderer - Makefile targets:"
	@echo "  make              - Build fractals and tests"
	@echo "  make debug        - Build with debugging symbols"
	@echo "  make release      - Build optimized release"
	@echo "  make test         - Run tests"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make install      - Install binary to /usr/local/bin"
	@echo "  make help         - Show this help message"

# Создание директорий
$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(TESTDIR):
	@mkdir -p $(TESTDIR)

# Компиляция объектных файлов
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TESTDIR)/%.o: $(SRCDIR)/%.c | $(TESTDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(MAIN_OBJ): $(SRCDIR)/main.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJ): $(SRCDIR)/test_main.c | $(TESTDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Линковка
$(MAIN_BIN): $(OBJECTS) $(MAIN_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LIBS)
	@echo "✓ Built $(MAIN_BIN)"

$(TEST_BIN): $(OBJECTS) $(TEST_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LIBS)
	@echo "✓ Built $(TEST_BIN)"

# Debug сборка
debug: CFLAGS = $(DEBUGFLAGS) -std=c99 -Wall -Wextra
debug: clean $(MAIN_BIN) $(TEST_BIN)
	@echo "✓ Debug build complete"

# Release сборка
release: CFLAGS = -Wall -Wextra -Werror -O3 -std=c99 -DHAVE_PNG
release: clean $(MAIN_BIN) $(TEST_BIN)
	@echo "✓ Release build complete"

# Запуск тестов
test: $(TEST_BIN)
	@echo "Running tests..."
	./$(TEST_BIN)

# Запуск программы
run: $(MAIN_BIN)
	./$(MAIN_BIN)

# Быстрый тест (малое разрешение)
quicktest: $(MAIN_BIN)
	./$(MAIN_BIN) --test

# Чистка
clean:
	rm -rf $(OBJDIR) $(TESTDIR)
	rm -f $(MAIN_BIN) $(TEST_BIN)
	rm -f *.png *.ppm
	@echo "✓ Cleaned"

# Установка
install: $(MAIN_BIN)
	install -m 755 $(MAIN_BIN) /usr/local/bin/
	@echo "✓ Installed $(MAIN_BIN) to /usr/local/bin/"

# Информация о сборке
info:
	@echo "Fractal Renderer Build Information"
	@echo "===================================="
	@echo "Compiler: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "Libs: $(LIBS)"
	@echo "PNG Support: $(HAVE_PNG)"
	@echo "Image Source: $(IMAGE_SRC)"
	@echo "Main binary: $(MAIN_BIN)"
	@echo "Test binary: $(TEST_BIN)"

# Анализ кода
lint:
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRCDIR)/*.c

.SILENT: info help
