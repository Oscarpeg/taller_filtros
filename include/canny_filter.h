#pragma once

#include <opencv2/opencv.hpp>

namespace filtros {

class CannyManual {
public:
    // Constructor con umbrales bajo y alto, y sigma del gaussiano
    CannyManual(double umbral_bajo, double umbral_alto, double sigma = 1.4);

    // Pipeline completo de Canny, retorna imagen de bordes CV_8U
    cv::Mat aplicar(const cv::Mat& gris);

private:
    double umbral_bajo_;
    double umbral_alto_;
    double sigma_;

    // Etapa 1: Suavizado Gaussiano
    cv::Mat suavizar(const cv::Mat& gris);

    // Etapa 2: Gradientes con Sobel -> magnitud y dirección
    void calcularGradientes(const cv::Mat& suavizada,
                            cv::Mat& magnitud, cv::Mat& direccion);

    // Etapa 3: Non-Maximum Suppression
    // Adelgaza bordes: solo mantiene el pixel si es máximo local
    // en la dirección perpendicular al borde
    cv::Mat nonMaxSuppression(const cv::Mat& magnitud, const cv::Mat& direccion);

    // Etapa 4: Double Threshold
    // Clasifica pixeles en: FUERTE (255), DEBIL (128), SUPRIMIDO (0)
    cv::Mat doubleThreshold(const cv::Mat& nms);

    // Etapa 5: Hysteresis
    // Un pixel DEBIL se convierte en FUERTE solo si está conectado
    // a un pixel FUERTE (8-vecinos)
    cv::Mat hysteresis(const cv::Mat& dt);
};

} // namespace filtros
