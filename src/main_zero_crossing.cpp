#include "log_filter.h"
#include "zero_crossing.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[Zero Crossing] LoG + deteccion cruces por cero | ESC para salir" << std::endl;

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        // Aplicar LoG
        cv::Mat log_result = filtros::aplicarLoG(gris, 5, 1.4);

        // Detectar cruces por cero
        cv::Mat bordes = filtros::zeroCrossing(log_result, 8.0);

        cv::imshow("Original", small);
        cv::imshow("Zero Crossing (bordes)", bordes);

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
