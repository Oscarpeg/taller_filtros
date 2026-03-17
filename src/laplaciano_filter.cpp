#include "laplaciano_filter.h"
#include "convolucion.h"

namespace filtros {

cv::Mat kernelLaplaciano4() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
         0,  1,  0,
         1, -4,  1,
         0,  1,  0);
    return k;
}

cv::Mat kernelLaplaciano8() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
         1,  1,  1,
         1, -8,  1,
         1,  1,  1);
    return k;
}

cv::Mat aplicarLaplaciano(const cv::Mat& gris, bool ocho_vecinos) {
    cv::Mat kernel = ocho_vecinos ? kernelLaplaciano8() : kernelLaplaciano4();
    return utils::convolucion(gris, kernel);
}

} // namespace filtros
