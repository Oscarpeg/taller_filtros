#include "sobel_filter.h"
#include "convolucion.h"

namespace filtros {

cv::Mat kernelSobelX() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
        -1,  0,  1,
        -2,  0,  2,
        -1,  0,  1);
    return k;
}

cv::Mat kernelSobelY() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
        -1, -2, -1,
         0,  0,  0,
         1,  2,  1);
    return k;
}

void aplicarSobel(const cv::Mat& gris, cv::Mat& gradX, cv::Mat& gradY) {
    gradX = utils::convolucion(gris, kernelSobelX());
    gradY = utils::convolucion(gris, kernelSobelY());
}

} // namespace filtros
