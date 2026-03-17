#include "laplaciano_filter.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[Laplaciano] 4-vecinos y 8-vecinos | ESC para salir" << std::endl;

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        cv::Mat lap4 = filtros::aplicarLaplaciano(gris, false);
        cv::Mat lap8 = filtros::aplicarLaplaciano(gris, true);

        cv::imshow("Original", small);
        cv::imshow("Laplaciano 4-vecinos", utils::normalizar(lap4));
        cv::imshow("Laplaciano 8-vecinos", utils::normalizar(lap8));

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
