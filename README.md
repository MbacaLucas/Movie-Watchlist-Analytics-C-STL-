# 🎬 Movie Watchlist & Analytics (C++ STL)

![C++](https://img.shields.io/badge/C++-17-blue.svg?style=flat-square&logo=c%2B%2B)
![UX](https://img.shields.io/badge/UX-ANSI--Colors-green.svg?style=flat-square)
![Algorithms](https://img.shields.io/badge/STL-Count__If%20%7C%20Accumulate-yellow.svg?style=flat-square)

Un sistema de gestión de cinemateca personal que permite organizar películas por géneros, calificarlas y realizar un seguimiento de los títulos pendientes.

## 🚀 Características Principales
* **UX Inmersiva**: Implementación de funciones de `loading` y alertas de error con códigos de color ANSI y retardos de tiempo (`std::this_thread`).
* **Análisis de Datos con STL**:
    * `std::count_if`: Para filtrar y contabilizar películas no vistas.
    * `std::accumulate`: Para el cálculo del rating promedio de la colección.
* **Manejo de Tipos Estricto**: Uso de inicialización uniforme y resolución de errores de *narrowing* mediante deducción de tipos (`auto`).

## 📊 Ejemplo de Salida
```text
Title               Genre          Rating    Watched?
-------------------------------------------------------
Inception           Sci-Fi         9.5       ✅ YES
The Godfather       Drama          10.0      ✅ YES
Interstellar        Sci-Fi         8.8       ⏳ PENDING
=======================================================
MOVIES PENDING TO WATCH: 1
AVERAGE RATING:          9.43/10
