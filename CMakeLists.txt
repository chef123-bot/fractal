cmake_minimum_required(VERSION 3.15)
project(Fractals C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror -O2")

# Включить поддержку assert() для отладки
add_definitions(-DDEBUG_ENABLED)

# Найти zlib для PNG
find_package(ZLIB REQUIRED)

# Найти libpng
find_package(PNG REQUIRED)

include_directories(${PNG_INCLUDE_DIR})

# Исходные файлы библиотеки
set(FRACTAL_SOURCES
    src/fractal.c
    src/image.c
    src/color.c
)

# Создать статическую библиотеку
add_library(fractal_lib STATIC ${FRACTAL_SOURCES})
target_link_libraries(fractal_lib ${PNG_LIBRARIES} ${ZLIB_LIBRARIES})

# Главное приложение
add_executable(fractals src/main.c)
target_link_libraries(fractals fractal_lib ${PNG_LIBRARIES} ${ZLIB_LIBRARIES})

# Тесты
enable_testing()
add_executable(fractal_tests src/test_main.c)
target_link_libraries(fractal_tests fractal_lib ${PNG_LIBRARIES} ${ZLIB_LIBRARIES})
add_test(NAME FractalTests COMMAND fractal_tests)

# Опции установки
install(TARGETS fractals DESTINATION bin)
install(FILES README.md DESTINATION share/doc/fractals)
