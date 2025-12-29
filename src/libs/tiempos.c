#include "tiempos.h"

void timer_start(timer *t) {
    #ifdef _WIN32
        QueryPerformanceFrequency(&t->frecuencia);
        QueryPerformanceCounter(&t->inicio);
    #else
        clock_gettime(CLOCK_MONOTONIC, &t->inicio);
    #endif
}

double timer_stop(timer *t) {
    #ifdef _WIN32
        LARGE_INTEGER fin;
        QueryPerformanceCounter(&fin);

        return (double)(fin.QuadPart - t->inicio.QuadPart) / (double)t->frecuencia.QuadPart;
    #else
        struct timespec fin;
        clock_gettime(CLOCK_MONOTONIC, &fin);

        return (fin.tv_sec - t->inicio.tv_sec) + (fin.tv_nsec - t->inicio.tv_nsec) / 1e9;
    #endif
}
