# Taller Filtros - Procesamiento de Imágenes
 

---
 
## Descripción
 
Implementación manual de 7 filtros de detección de bordes en C++ con OpenCV.  
Todas las convoluciones y algoritmos están hechos desde cero (sin usar funciones automáticas de OpenCV).
 
| Ejecutable | Filtro | Descripción |
|---|---|---|
| `log_filter` | LoG | Laplacian of Gaussian (Gauss 5×5 + Laplaciano) |
| `zero_crossing` | Zero Crossing | LoG + detección de cruces por cero |
| `sobel_filter` | Sobel | Gradientes Gx y Gy con kernel 3×3 estándar |
| `scharr_filter` | Scharr | Gradientes con kernel optimizado (pesos 3-10-3) |
| `laplaciano` | Laplaciano | Laplaciano 4-vecinos y 8-vecinos |
| `sobel_magnitude` | Sobel Magnitude | Magnitud del gradiente √(Gx² + Gy²) |
| `canny_filter` | Canny | Implementación completa: Gauss → Sobel → NMS → Double Threshold → Hysteresis |
 
---
 
## Requisitos
 
- C++17
- OpenCV 4.x
- CMake 3.15+
 
---
 
## Compilación
 
```bash
cd taller_filtros
mkdir build
cd build
cmake ..
make -j4
```
 
---
 
## Ejecución
 
Cada filtro es un ejecutable independiente. Se puede usar con **cámara** o con **video**.
 
### Con cámara (sin argumentos)
 
```bash
./log_filter
./zero_crossing
./sobel_filter
./scharr_filter
./laplaciano
./sobel_magnitude
./canny_filter
```
