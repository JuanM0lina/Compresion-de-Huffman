#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdatomic.h>
#ifdef _WIN32
    #include <windows.h>
#elif __linux__
    #include <unistd.h>
    #include <pthread.h>
#endif
#include "libs/diseno.h"
#include "libs/tiempos.h"
#include "compresion.h"

void menu_comprimir();
void menu_descomprimir();
void pantalla_despedida();

#ifdef _WIN32
    DWORD WINAPI pantalla_carga(void* params);
#elif __linux__
    void *pantalla_carga(void* params);
#endif

int main() {
    unsigned char opcion = 0;

    Color color1 = {156, 41, 178};
    Color color2 = {63, 81, 182};
    Color color3 = {139, 195, 73};

    while(opcion != 3) {
        clrscr();
        unsigned char x = 23;
        unsigned char y = 1;
        x = print_letra('A', x, y, color1, color2, color3);
        x = print_letra('L', x, y, color1, color2, color3);
        x = print_letra('G', x, y, color1, color2, color3);
        x = print_letra('O', x, y, color1, color2, color3);
        x = print_letra('R', x, y, color1, color2, color3);
        x = print_letra('I', x, y, color1, color2, color3);
        x = print_letra('T', x, y, color1, color2, color3);
        x = print_letra('M', x, y, color1, color2, color3);
        x = print_letra('O', x, y, color1, color2, color3);
        x += 6;
        x = print_letra('D', x, y, color1, color2, color3);
        x = print_letra('E', x, y, color1, color2, color3);

        x = 39;
        y += 5;
        x = print_letra('H', x, y, color1, color2, color3);
        x = print_letra('U', x, y, color1, color2, color3);
        x = print_letra('F', x, y, color1, color2, color3);
        x = print_letra('F', x, y, color1, color2, color3);
        x = print_letra('M', x, y, color1, color2, color3);
        x = print_letra('A', x, y, color1, color2, color3);
        x = print_letra('N', x, y, color1, color2, color3);
        color_default();

        y += 7;
        gotoxy(4, y);
        printf("Selecciona una opci%cn:", 162);
        gotoxy(7, y+=2);
        printf("1.- Comprimir archivo");
        gotoxy(7, ++y);
        printf("2.- Descomprimir archivo");
        gotoxy(7, ++y);
        printf("3.- Salir");
        gotoxy(4, y+=2);
        printf("Opci%cn: ", 162);
        color_foreground("CIAN CLARO");
        
        char buffer[3];
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        opcion = atoi(buffer);
        color_default();

        if(opcion == 1) {
            menu_comprimir();
        } else if(opcion == 2) {
            atomic_bool acabo = false;
            
            #ifdef _WIN32
                HANDLE thread = CreateThread(NULL, 0, pantalla_carga, &acabo, 0, NULL);
                if(!thread) {
                    color_foreground("ROJO");
                    printf("Error creando el hilo");

                    color_default();
                    exit(1);
                }
            #elif __linux__
                pthread_t thread;
                int id = pthread_create(&thread, NULL, pantalla_carga, (void *)&acabo);
                if(0 != id) {
                    color_foreground("ROJO");
                    printf("Error creando el hilo");

                    color_default();
                    exit(1);
                }
            #endif
    
            timer t;
            timer_start((void *)&t);
            descomprimir_archivo("compressed");
            double tiempo = timer_stop((void *)&t);

            atomic_store(&acabo, true);
            #ifdef _WIN32
                WaitForSingleObject(thread, INFINITE);
            #elif __linux__
                pthread_join(thread, NULL);
            #endif
            color_default();
            gotoxy(7, 23);
            printf("Tiempo: %.6f segundos\n", tiempo);
            getchar(); 
        } else if(opcion == 3) {
            pantalla_despedida();
            printf("\n");
        }
    }

    color_default();
    return 0;
}

void menu_comprimir() {
    clrscr();

    Color color1 = {175, 33, 61};
    Color color2 = {128, 128, 128};
    Color color3 = {250, 250, 250};
    
    unsigned char x = 34;
    unsigned char y = 1;
    x = print_letra('C', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);
    x = print_letra('M', x, y, color1, color2, color3);
    x = print_letra('P', x, y, color1, color2, color3);
    x = print_letra('R', x, y, color1, color2, color3);
    x = print_letra('I', x, y, color1, color2, color3);
    x = print_letra('M', x, y, color1, color2, color3);
    x = print_letra('I', x, y, color1, color2, color3);
    x = print_letra('R', x, y, color1, color2, color3);

    x = 41;
    y += 5;
    x = print_letra('A', x, y, color1, color2, color3);
    x = print_letra('R', x, y, color1, color2, color3);
    x = print_letra('C', x, y, color1, color2, color3);
    x = print_letra('H', x, y, color1, color2, color3);
    x = print_letra('I', x, y, color1, color2, color3);
    x = print_letra('V', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);
    color_default();
    
    char nombre[256];
    y += 7;
    gotoxy(7, y);
    printf("Nombre del archivo a comprimir: ");
    color_foreground("CIAN CLARO");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';
    color_default();
    
    char respuesta[3];
    respuesta[0] = '-';
    respuesta[1] = '\0';
    while(strcmp(respuesta, "y") != 0 && strcmp(respuesta, "n") != 0) {
        gotoxy(50, y+2);
        printf("      ");
        gotoxy(7, y+2);
        printf("%cDesea crear la tabla de frecuencias? (y/n): ", 168);
        color_foreground("CIAN CLARO");
        fgets(respuesta, sizeof(respuesta), stdin);
        respuesta[strcspn(respuesta, "\n")] = '\0';
        color_default();
    }
    
    atomic_bool acabo = false;

    #ifdef _WIN32
        HANDLE thread = CreateThread(NULL, 0, pantalla_carga, &acabo, 0, NULL);
        if(!thread) {
            color_foreground("ROJO");
            printf("Error creando el hilo");

            color_default();
            exit(1);
        }
    #elif __linux__
        pthread_t thread;
        pthread_create(&thread, NULL, pantalla_carga, &acabo);
    #endif
    
    timer t;
    timer_start(&t);
    comprimir_archivo(nombre, strcmp(respuesta, "y") == 0);
    double tiempo = timer_stop(&t);

    atomic_store(&acabo, true);
    #ifdef _WIN32
        WaitForSingleObject(thread, INFINITE);
    #elif __linux__
        pthread_join(thread, NULL);
    #endif
    color_default();
    gotoxy(7, 23);
    printf("Tiempo: %.6f segundos\n", tiempo);
    getchar(); 
}

void pantalla_despedida() {
    clrscr();
    print_pochita(44, 2);

    Color color1 = {255, 255, 200};
    Color color2 = {255, 198, 22};
    Color color3 = {153, 112, 0};

    unsigned char x = 30;
    unsigned char y = 15;

    x = print_letra('H', x, y, color1, color2, color3);
    x = print_letra('A', x, y, color1, color2, color3);
    x = print_letra('S', x, y, color1, color2, color3);
    x = print_letra('T', x, y, color1, color2, color3);
    x = print_letra('A', x, y, color1, color2, color3);
    x += 6;
    x = print_letra('L', x, y, color1, color2, color3);
    x = print_letra('U', x, y, color1, color2, color3);
    x = print_letra('E', x, y, color1, color2, color3);
    x = print_letra('G', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);

}

#ifdef _WIN32
    DWORD WINAPI pantalla_carga(void* params)
#elif __linux__
    void *pantalla_carga(void* params)
#endif
{
    atomic_bool *acabo = (atomic_bool *)params;
    clrscr();
    print_pochita(44, 2);

    Color color1 = {33, 225, 0};
    Color color2 = {33, 167, 0};
    Color color3 = {33, 100, 73};

    unsigned char x = 29;
    unsigned char y = 15;
    x = print_letra('E', x, y, color1, color2, color3);
    x = print_letra('N', x, y, color1, color2, color3);
    x += 6;
    x = print_letra('P', x, y, color1, color2, color3);
    x = print_letra('R', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);
    x = print_letra('C', x, y, color1, color2, color3);
    x = print_letra('E', x, y, color1, color2, color3);
    x = print_letra('S', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);
    fflush(stdout);
    
    while (!atomic_load(acabo)) {
        x = 84;
        if(atomic_load(acabo)) break;
        esperar(120);
        x = print_letra('.', x, y, color1, color2, color3);
        fflush(stdout);
        if(atomic_load(acabo)) break;
        esperar(120);
        x = print_letra('.', x, y, color1, color2, color3);
        fflush(stdout);
        if(atomic_load(acabo)) break;
        esperar(120);
        x = print_letra('.', x, y, color1, color2, color3);
        fflush(stdout);
        if(atomic_load(acabo)) break;
        esperar(150);
        x = 84;
        gotoxy(x, y+3);
        printf("        ");
        gotoxy(x, y+4);
        printf("        ");
        gotoxy(0, 0);
        fflush(stdout);
    }
    gotoxy(29, y);
    printf("                                                                 ");
    gotoxy(29, y+1);
    printf("                                                                 ");
    gotoxy(29, y+2);
    printf("                                                                 ");
    gotoxy(29, y+3);
    printf("                                                                 ");
    gotoxy(29, y+4);
    printf("                                                                 ");
    
    color1.R = 255;
    color1.G = 217;
    color1.B = 81;
    color2.R = 255;
    color2.G = 178;
    color2.B = 25;
    color3.R = 153;
    color3.G = 112;
    color3.B = 0;

    x = 32;
    x = print_letra('F', x, y, color1, color2, color3);
    x = print_letra('I', x, y, color1, color2, color3);
    x = print_letra('N', x, y, color1, color2, color3);
    x = print_letra('A', x, y, color1, color2, color3);
    x = print_letra('L', x, y, color1, color2, color3);
    x = print_letra('I', x, y, color1, color2, color3);
    x = print_letra('Z', x, y, color1, color2, color3);
    x = print_letra('A', x, y, color1, color2, color3);
    x = print_letra('D', x, y, color1, color2, color3);
    x = print_letra('O', x, y, color1, color2, color3);

    return 0;
}
