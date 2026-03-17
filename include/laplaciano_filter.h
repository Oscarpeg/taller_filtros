#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Kernel Laplaciano 3x3 (4-vecinos)
//  0  1  0
//  1 -4  1
//  0  1  0
cv::Mat kernelLaplaciano4();

// Kernel Laplaciano 3x3 (8-vecinos, incluye diagonales)
//  1  1  1
//  1 -8  1
//  1  1  1
cv::Mat kernelLaplaciano8();

// Aplica Laplaciano, retorna resultado CV_64F
cv::Mat aplicarLaplaciano(const cv::Mat& gris, bool ocho_vecinos = false);

} // namespace filtros
