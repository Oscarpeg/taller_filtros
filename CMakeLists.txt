cmake_minimum_required(VERSION 3.15)
project(TallerFiltros CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS} include)

# Biblioteca con TODOS los filtros y utilidades compartidas
add_library(filtros STATIC
    src/convolucion.cpp
    src/log_filter.cpp
    src/zero_crossing.cpp
    src/sobel_filter.cpp
    src/scharr_filter.cpp
    src/laplaciano_filter.cpp
    src/sobel_magnitude.cpp
    src/canny_filter.cpp
)
target_link_libraries(filtros ${OpenCV_LIBS})

# --- 7 ejecutables (solo el main de cada uno) ---

add_executable(log_filter       src/main_log.cpp)
add_executable(zero_crossing    src/main_zero_crossing.cpp)
add_executable(sobel_filter     src/main_sobel.cpp)
add_executable(scharr_filter    src/main_scharr.cpp)
add_executable(laplaciano       src/main_laplaciano.cpp)
add_executable(sobel_magnitude  src/main_sobel_mag.cpp)
add_executable(canny_filter     src/main_canny.cpp)

# Enlazar todos con la biblioteca de filtros
foreach(target log_filter zero_crossing sobel_filter scharr_filter laplaciano sobel_magnitude canny_filter)
    target_link_libraries(${target} filtros ${OpenCV_LIBS})
endforeach()
