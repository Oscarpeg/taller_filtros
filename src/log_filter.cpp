#include "log_filter.h"
#include "convolucion.h"
#include <cmath>

namespace filtros {

cv::Mat kernelGaussiano(int size, double sigma) {
    cv::Mat k(size, size, CV_64F);
    int centro = size / 2;
    double suma = 0.0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            double x = i - centro;
            double y = j - centro;
            double val = (1.0 / (2.0 * CV_PI * sigma * sigma)) *
                         exp(-(x*x + y*y) / (2.0 * sigma * sigma));
            k.at<double>(i, j) = val;
            suma += val;
        }
    }
    // Normalizar para que sume 1
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            k.at<double>(i, j) /= suma;

    return k;
}

cv::Mat kernelLaplaciano3x3() {
    cv::Mat k = (cv::Mat_<double>(3, 3) <<
         0,  1,  0,
         1, -4,  1,
         0,  1,  0);
    return k;
}

cv::Mat aplicarLoG(const cv::Mat& gris, int ksize, double sigma) {
    // Paso 1: suavizar con Gaussiano
    cv::Mat kG = kernelGaussiano(ksize, sigma);
    cv::Mat suavizada_d = utils::convolucion(gris, kG);
    cv::Mat suavizada = utils::recortar(suavizada_d);

    // Paso 2: aplicar Laplaciano
    cv::Mat kL = kernelLaplaciano3x3();
    cv::Mat resultado = utils::convolucion(suavizada, kL);

    return resultado; // CV_64F con negativos
}

} // namespace filtros
