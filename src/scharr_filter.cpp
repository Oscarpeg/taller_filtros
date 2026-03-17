#include "scharr_filter.h"
#include "convolucion.h"

namespace filtros {

cv::Mat kernelScharrX() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
         -3,   0,   3,
        -10,   0,  10,
         -3,   0,   3);
    return k;
}

cv::Mat kernelScharrY() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
         -3, -10,  -3,
          0,   0,   0,
          3,  10,   3);
    return k;
}

void aplicarScharr(const cv::Mat& gris, cv::Mat& gradX, cv::Mat& gradY) {
    gradX = utils::convolucion(gris, kernelScharrX());
    gradY = utils::convolucion(gris, kernelScharrY());
}

} // namespace filtros
