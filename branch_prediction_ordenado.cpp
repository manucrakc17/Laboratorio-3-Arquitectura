#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <numeric>

// Función que suma elementos según un umbral, generando una rama condicional
long long sum_if(const std::vector<int>& data, int threshold) {
    long long sum = 0;
    for (int val : data) {
        if (val > threshold) { // <- Aquí se genera la bifurcación condicional
            sum += val;
        }
    }
    return sum;
}

int main(int argc, char* argv[]) {
    // 100 millones de elementos para que perf tenga suficientes muestras
    const size_t N = 100000000; 
    std::vector<int> data(N);

    // Inicialización con patrón predecible: valores perfectamente ordenados
    std::iota(data.begin(), data.end(), 0); // 0, 1, 2, ..., N-1

    // Umbral en la mitad -> primera mitad dará 'false', segunda mitad dará 'true'
    int threshold = N / 2;

    // =========================================================================
    // ESCENARIO 1: Datos Predecibles
    // =========================================================================
    std::cout << "Ejecutando con datos predecibles (ordenados)..." << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    long long result1 = sum_if(data, threshold);
    auto end = std::chrono::high_resolution_clock::now();
    
    double time_pred = std::chrono::duration<double>(end - start).count();
    std::cout << "Resultado: " << result1 << " | Tiempo: " << time_pred << "s" << std::endl;

    return 0;
}