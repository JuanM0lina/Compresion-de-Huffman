#ifndef TIMER_H
#define TIMER_H

#ifdef _WIN32
    #include <windows.h>
#else
    #include <time.h>
#endif

typedef struct timer {
    #ifdef _WIN32
        LARGE_INTEGER inicio;
        LARGE_INTEGER frecuencia;
    #else
        struct timespec inicio;
    #endif
} timer;

void timer_start(timer *t);
double timer_stop(timer *t); // segundos

#endif
