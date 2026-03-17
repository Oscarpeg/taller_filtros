#include "canny_filter.h"
#include "convolucion.h"
#include <cmath>
#include <iostream>

namespace filtros {

// ============================================================
// Constructor
// ============================================================
CannyManual::CannyManual(double umbral_bajo, double umbral_alto, double sigma)
    : umbral_bajo_(umbral_bajo), umbral_alto_(umbral_alto), sigma_(sigma) {}

// ============================================================
// Pipeline completo
// ============================================================
cv::Mat CannyManual::aplicar(const cv::Mat& gris) {
    // Etapa 1: Suavizar con Gaussiano
    cv::Mat suavizada = suavizar(gris);

    // Etapa 2: Calcular gradientes (magnitud + dirección)
    cv::Mat magnitud, direccion;
    calcularGradientes(suavizada, magnitud, direccion);

    // Etapa 3: Non-Maximum Suppression (adelgazar bordes)
    cv::Mat nms = nonMaxSuppression(magnitud, direccion);

    // Etapa 4: Double Threshold (clasificar fuerte/débil/suprimido)
    cv::Mat dt = doubleThreshold(nms);

    // Etapa 5: Hysteresis (conectar débiles a fuertes)
    cv::Mat bordes = hysteresis(dt);

    return bordes;
}

// ============================================================
// Etapa 1: Suavizado Gaussiano
// ============================================================
cv::Mat CannyManual::suavizar(const cv::Mat& gris) {
    int ksize = 5;
    cv::Mat kernel(ksize, ksize, CV_64F);
    int centro = ksize / 2;
    double suma = 0.0;

    for (int i = 0; i < ksize; i++) {
        for (int j = 0; j < ksize; j++) {
            double x = i - centro;
            double y = j - centro;
            double val = (1.0 / (2.0 * CV_PI * sigma_ * sigma_)) *
                         exp(-(x*x + y*y) / (2.0 * sigma_ * sigma_));
            kernel.at<double>(i, j) = val;
            suma += val;
        }
    }
    for (int i = 0; i < ksize; i++)
        for (int j = 0; j < ksize; j++)
            kernel.at<double>(i, j) /= suma;

    cv::Mat resultado_d = utils::convolucion(gris, kernel);
    return utils::recortar(resultado_d);
}

// ============================================================
// Etapa 2: Gradientes Sobel -> Magnitud y Dirección
// ============================================================
void CannyManual::calcularGradientes(const cv::Mat& suavizada,
                                      cv::Mat& magnitud, cv::Mat& direccion) {
    // Kernels Sobel
    cv::Mat kx = (cv::Mat_<double>(3, 3) <<
        -1,  0,  1,
        -2,  0,  2,
        -1,  0,  1);

    cv::Mat ky = (cv::Mat_<double>(3, 3) <<
        -1, -2, -1,
         0,  0,  0,
         1,  2,  1);

    cv::Mat gx = utils::convolucion(suavizada, kx);
    cv::Mat gy = utils::convolucion(suavizada, ky);

    int rows = suavizada.rows;
    int cols = suavizada.cols;
    magnitud = cv::Mat(rows, cols, CV_64F);
    direccion = cv::Mat(rows, cols, CV_64F);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double vx = gx.at<double>(i, j);
            double vy = gy.at<double>(i, j);
            magnitud.at<double>(i, j) = std::sqrt(vx * vx + vy * vy);
            direccion.at<double>(i, j) = std::atan2(vy, vx);
        }
    }
}

// ============================================================
// Etapa 3: Non-Maximum Suppression
//
// Para cada pixel, miramos en la dirección del gradiente.
// Si el pixel NO es el máximo local en esa dirección, se suprime.
//
// Cuantizamos el ángulo a 4 direcciones:
//   0°   → comparar con izquierda y derecha
//   45°  → comparar con diagonal ↗ y ↙
//   90°  → comparar con arriba y abajo
//   135° → comparar con diagonal ↘ y ↖
// ============================================================
cv::Mat CannyManual::nonMaxSuppression(const cv::Mat& magnitud,
                                        const cv::Mat& direccion) {
    int rows = magnitud.rows;
    int cols = magnitud.cols;
    cv::Mat nms = cv::Mat::zeros(rows, cols, CV_64F);

    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            double mag = magnitud.at<double>(i, j);
            double angulo = direccion.at<double>(i, j);

            // Convertir a grados positivos [0, 180)
            double grados = angulo * 180.0 / CV_PI;
            if (grados < 0) grados += 180.0;

            double vecino1 = 0.0, vecino2 = 0.0;

            // Cuantizar a 4 direcciones
            if ((grados >= 0 && grados < 22.5) || (grados >= 157.5 && grados <= 180)) {
                // Dirección 0°: comparar con izquierda y derecha
                vecino1 = magnitud.at<double>(i, j - 1);
                vecino2 = magnitud.at<double>(i, j + 1);
            }
            else if (grados >= 22.5 && grados < 67.5) {
                // Dirección 45°: comparar con diagonales ↗ ↙
                vecino1 = magnitud.at<double>(i - 1, j + 1);
                vecino2 = magnitud.at<double>(i + 1, j - 1);
            }
            else if (grados >= 67.5 && grados < 112.5) {
                // Dirección 90°: comparar con arriba y abajo
                vecino1 = magnitud.at<double>(i - 1, j);
                vecino2 = magnitud.at<double>(i + 1, j);
            }
            else if (grados >= 112.5 && grados < 157.5) {
                // Dirección 135°: comparar con diagonales ↘ ↖
                vecino1 = magnitud.at<double>(i - 1, j - 1);
                vecino2 = magnitud.at<double>(i + 1, j + 1);
            }

            // Solo mantener si es máximo local
            if (mag >= vecino1 && mag >= vecino2) {
                nms.at<double>(i, j) = mag;
            }
            // Si no, queda en 0 (suprimido)
        }
    }
    return nms;
}

// ============================================================
// Etapa 4: Double Threshold
//
// Clasifica cada pixel después de NMS en tres categorías:
//   FUERTE (255): magnitud >= umbral_alto  → borde seguro
//   DEBIL  (128): umbral_bajo <= mag < umbral_alto → candidato
//   SUPRIMIDO (0): magnitud < umbral_bajo → no es borde
// ============================================================
cv::Mat CannyManual::doubleThreshold(const cv::Mat& nms) {
    int rows = nms.rows;
    int cols = nms.cols;
    cv::Mat dt = cv::Mat::zeros(rows, cols, CV_8U);

    // Normalizar magnitud al rango [0, 255] para aplicar umbrales
    double maxVal = 0.0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (nms.at<double>(i, j) > maxVal)
                maxVal = nms.at<double>(i, j);

    if (maxVal < 1e-10) return dt;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double val = (nms.at<double>(i, j) / maxVal) * 255.0;

            if (val >= umbral_alto_) {
                dt.at<uchar>(i, j) = 255;  // FUERTE
            } else if (val >= umbral_bajo_) {
                dt.at<uchar>(i, j) = 128;  // DEBIL
            }
            // else: queda en 0 (SUPRIMIDO)
        }
    }
    return dt;
}

// ============================================================
// Etapa 5: Hysteresis Edge Tracking
//
// Recorre la imagen. Un pixel DEBIL (128) se promueve a
// FUERTE (255) solo si al menos uno de sus 8 vecinos es FUERTE.
// Se repite hasta que no haya más cambios.
// Los DEBIL que no se conectan a ningún FUERTE se eliminan (→ 0).
// ============================================================
cv::Mat CannyManual::hysteresis(const cv::Mat& dt) {
    int rows = dt.rows;
    int cols = dt.cols;
    cv::Mat resultado = dt.clone();

    // Offsets para los 8 vecinos
    int dx[8] = {-1, -1, -1,  0, 0,  1, 1, 1};
    int dy[8] = {-1,  0,  1, -1, 1, -1, 0, 1};

    // Iterar hasta convergencia
    bool cambio = true;
    while (cambio) {
        cambio = false;
        for (int i = 1; i < rows - 1; i++) {
            for (int j = 1; j < cols - 1; j++) {
                if (resultado.at<uchar>(i, j) == 128) {
                    // Revisar 8 vecinos
                    bool conectado = false;
                    for (int k = 0; k < 8; k++) {
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        if (resultado.at<uchar>(ni, nj) == 255) {
                            conectado = true;
                            break;
                        }
                    }
                    if (conectado) {
                        resultado.at<uchar>(i, j) = 255;
                        cambio = true;
                    }
                }
            }
        }
    }

    // Eliminar los DEBIL que quedaron sin conectar
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (resultado.at<uchar>(i, j) == 128) {
                resultado.at<uchar>(i, j) = 0;
            }
        }
    }

    return resultado;
}

} // namespace filtros
