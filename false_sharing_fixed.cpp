#include <iostream>
#include <chrono>
#include <omp.h>

// Estructura optimizada: Forzamos que cada variable tenga su propia línea de 64 bytes
struct AlignedCounters {
    alignas(64) long long counter1; // Forzamos alineación a los primeros 64 bytes
    alignas(64) long long counter2; // Forzamos alineación a los siguientes 64 bytes
} counters;

void work_on_counter1(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        counters.counter1++;
    }
}

void work_on_counter2(int iterations) {
    for (int i = 0; i < iterations; ++i) {
        counters.counter2++;
    }
}

int main() {
    const long long ITER = 500000000; 

    double start = omp_get_wtime();

    #pragma omp parallel sections
    {
        #pragma omp section
        work_on_counter1(ITER);

        #pragma omp section
        work_on_counter2(ITER);
    }

    double end = omp_get_wtime();

    std::cout << "Tiempo SIN falso compartido (Alineado): " << (end - start) << "s" << std::endl;
    std::cout << "counter1 = " << counters.counter1 
              << ", counter2 = " << counters.counter2 << std::endl;

    return 0;
}