#include <iostream>
#include <chrono>
#include <omp.h> // Librería nativa para OpenMP

// Estructura que provoca falso compartido: ambos enteros de 8 bytes (long long)
// se ubican consecutivamente en la memoria, cayendo en la misma línea de 64 bytes.
struct Counters {
    long long counter1; // 8 bytes
    long long counter2; // 8 bytes
} counters; // Variable global

void work_on_counter1(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        counters.counter1++; // El Hilo 1 golpea constantemente este byte
    }
}

void work_on_counter2(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        counters.counter2++; // El Hilo 2 golpea constantemente este byte contiguo
    }
}

int main() {
    // 500 millones de incrementos por hilo para estresar el bus de coherencia
    const long long ITER = 500000000; 

    double start = omp_get_wtime(); // Cronómetro de OpenMP

    // Lanzamos las dos funciones en paralelo usando secciones de OpenMP
    #pragma omp parallel sections
    {
        #pragma omp section
        work_on_counter1(ITER);

        #pragma omp section
        work_on_counter2(ITER);
    }

    double end = omp_get_wtime();

    std::cout << "Tiempo con falso compartido: " << (end - start) << "s" << std::endl;
    std::cout << "counter1 = " << counters.counter1 
              << ", counter2 = " << counters.counter2 << std::endl;

    return 0;
}