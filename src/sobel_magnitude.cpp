#include "sobel_magnitude.h"
#include <cmath>

namespace filtros {

cv::Mat calcularMagnitud(const cv::Mat& gradX, const cv::Mat& gradY) {
    int rows = gradX.rows;
    int cols = gradX.cols;
    cv::Mat mag(rows, cols, CV_64F);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double gx = gradX.at<double>(i, j);
            double gy = gradY.at<double>(i, j);
            mag.at<double>(i, j) = std::sqrt(gx * gx + gy * gy);
        }
    }
    return mag;
}

cv::Mat calcularDireccion(const cv::Mat& gradX, const cv::Mat& gradY) {
    int rows = gradX.rows;
    int cols = gradX.cols;
    cv::Mat dir(rows, cols, CV_64F);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double gx = gradX.at<double>(i, j);
            double gy = gradY.at<double>(i, j);
            dir.at<double>(i, j) = std::atan2(gy, gx);
        }
    }
    return dir;
}

} // namespace filtros
