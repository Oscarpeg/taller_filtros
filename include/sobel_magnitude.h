#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Calcula la magnitud del gradiente: M(x,y) = sqrt(Gx² + Gy²)
// Entrada: gradX y gradY en CV_64F (de Sobel o Scharr)
// Salida:  magnitud en CV_64F
cv::Mat calcularMagnitud(const cv::Mat& gradX, const cv::Mat& gradY);

// Calcula la dirección del gradiente: θ(x,y) = atan2(Gy, Gx)
// Salida: ángulo en radianes, CV_64F
cv::Mat calcularDireccion(const cv::Mat& gradX, const cv::Mat& gradY);

} // namespace filtros
