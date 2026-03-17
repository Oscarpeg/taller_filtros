#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

// Detecta cruces por cero en el resultado del LoG
// Un borde existe donde pixeles vecinos cambian de signo
// umbral: diferencia mínima para considerarlo borde real
cv::Mat zeroCrossing(const cv::Mat& log_result, double umbral = 5.0);

} // namespace filtros
