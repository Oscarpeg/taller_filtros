#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Kernel Scharr X (más preciso que Sobel, pesos 3-10-3)
//  -3   0   3
// -10   0  10
//  -3   0   3
cv::Mat kernelScharrX();

// Kernel Scharr Y
//  -3  -10  -3
//   0    0   0
//   3   10   3
cv::Mat kernelScharrY();

// Aplica Scharr en X e Y
void aplicarScharr(const cv::Mat& gris, cv::Mat& gradX, cv::Mat& gradY);

} // namespace filtros
