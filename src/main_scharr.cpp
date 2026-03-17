#include "scharr_filter.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[Scharr] Kernel optimizado 3x3 | ESC para salir" << std::endl;

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        cv::Mat gx, gy;
        filtros::aplicarScharr(gris, gx, gy);

        cv::imshow("Original", small);
        cv::imshow("Scharr Gx", utils::normalizar(gx));
        cv::imshow("Scharr Gy", utils::normalizar(gy));

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
