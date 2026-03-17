#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Genera kernel Gaussiano 2D manual
// G(x,y) = 1/(2πσ²) · exp(-(x²+y²)/(2σ²))
cv::Mat kernelGaussiano(int size, double sigma);

// Genera kernel Laplaciano 3x3
cv::Mat kernelLaplaciano3x3();

// Aplica LoG: primero suaviza con Gauss, luego aplica Laplaciano
cv::Mat aplicarLoG(const cv::Mat& gris, int ksize, double sigma);

} // namespace filtros
