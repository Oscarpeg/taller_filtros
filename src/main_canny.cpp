#include "canny_filter.h"
#include "convolucion.h"
#include <iostream>

int main(int argc, char** argv) {
    auto cap = utils::abrirVideo(argc, argv);
    if (!cap.isOpened()) return -1;

    std::cout << "[Canny Manual] 5 etapas desde cero | ESC para salir" << std::endl;
    std::cout << "  Etapa 1: Suavizado Gaussiano" << std::endl;
    std::cout << "  Etapa 2: Gradientes Sobel (magnitud + direccion)" << std::endl;
    std::cout << "  Etapa 3: Non-Maximum Suppression" << std::endl;
    std::cout << "  Etapa 4: Double Threshold" << std::endl;
    std::cout << "  Etapa 5: Hysteresis Edge Tracking" << std::endl;

    // Umbrales: bajo=50, alto=150, sigma=1.4
    filtros::CannyManual canny(50.0, 150.0, 1.4);

    cv::Mat frame, small, gris;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::resize(frame, small, cv::Size(320, 240));
        gris = utils::convertirGris(small);

        cv::Mat bordes = canny.aplicar(gris);

        // Invertir: fondo blanco, líneas negras
        cv::Mat invertido(bordes.rows, bordes.cols, CV_8U);
        for (int i = 0; i < bordes.rows; i++)
            for (int j = 0; j < bordes.cols; j++)
                invertido.at<uchar>(i, j) = 255 - bordes.at<uchar>(i, j);

        cv::imshow("Original", small);
        cv::imshow("Canny Manual (bordes)", invertido);

        if (cv::waitKey(30) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}