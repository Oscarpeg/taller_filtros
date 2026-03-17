#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Kernel Sobel horizontal (detecta bordes verticales)
//  -1  0  1
//  -2  0  2
//  -1  0  1
cv::Mat kernelSobelX();

// Kernel Sobel vertical (detecta bordes horizontales)
//  -1 -2 -1
//   0  0  0
//   1  2  1
cv::Mat kernelSobelY();

// Aplica Sobel en X e Y, retorna ambos resultados (CV_64F)
void aplicarSobel(const cv::Mat& gris, cv::Mat& gradX, cv::Mat& gradY);

} // namespace filtros
