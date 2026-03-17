#include "sobel_filter.h"
#include "sobel_magnitude.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[Sobel Magnitude] sqrt(Gx^2 + Gy^2) | ESC para salir" << std::endl;

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        cv::Mat gx, gy;
        filtros::aplicarSobel(gris, gx, gy);

        cv::Mat magnitud = filtros::calcularMagnitud(gx, gy);

        cv::imshow("Original", small);
        cv::imshow("Sobel Magnitude", utils::normalizar(magnitud));

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
