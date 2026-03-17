#pragma once

#include <opencv2/opencv.hpp>
#include <string>

namespace utils {

// Convertir BGR a escala de grises manualmente
// Fórmula: 0.299*R + 0.587*G + 0.114*B
cv::Mat convertirGris(const cv::Mat& bgr);

// Convolución 2D manual (4 for anidados, zero-padding)
// Entrada: imagen CV_8U, kernel CV_64F
// Salida:  resultado CV_64F (sin recortar, conserva negativos)
cv::Mat convolucion(const cv::Mat& imagen, const cv::Mat& kernel);

// Normalizar CV_64F a CV_8U mapeando [min,max] -> [0,255]
cv::Mat normalizar(const cv::Mat& src);

// Recortar valores double a [0,255] y convertir a CV_8U
cv::Mat recortar(const cv::Mat& src);

// Abrir cámara o video, devuelve VideoCapture configurado
cv::VideoCapture abrirVideo(int argc, char** argv);

} // namespace utils
