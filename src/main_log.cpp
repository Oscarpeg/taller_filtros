#include "log_filter.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[LoG] Laplacian of Gaussian | ESC para salir" << std::endl;

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        // LoG con kernel gaussiano 5x5, sigma=1.4
        cv::Mat log_result = filtros::aplicarLoG(gris, 5, 1.4);
        cv::Mat log_visible = utils::normalizar(log_result);

        cv::imshow("Original", small);
        cv::imshow("LoG (Gauss 5x5 + Laplaciano)", log_visible);

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
