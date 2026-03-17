#include "zero_crossing.h"
#include <cmath>

namespace filtros {

cv::Mat zeroCrossing(const cv::Mat& log_result, double umbral) {
    int rows = log_result.rows;
    int cols = log_result.cols;
    cv::Mat bordes = cv::Mat::zeros(rows, cols, CV_8U);

    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            double c = log_result.at<double>(i, j);

            // Revisar 4 vecinos directos
            double vecinos[4] = {
                log_result.at<double>(i - 1, j),  // arriba
                log_result.at<double>(i + 1, j),  // abajo
                log_result.at<double>(i, j - 1),  // izquierda
                log_result.at<double>(i, j + 1)   // derecha
            };

            for (int k = 0; k < 4; k++) {
                // Cambio de signo Y diferencia > umbral
                if ((c > 0 && vecinos[k] < 0) || (c < 0 && vecinos[k] > 0)) {
                    if (std::abs(c - vecinos[k]) > umbral) {
                        bordes.at<uchar>(i, j) = 255;
                        break;
                    }
                }
            }
        }
    }
    return bordes;
}

} // namespace filtros
