#ifndef __DISENO
#define __DISENO

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
    #include <windows.h>
#elif __linux__
    #include <unistd.h>
#endif

#ifdef _WIN32
    #define UP char_up
    #define DOWN char_down
    #define FULL char_full
#else
    #define UP "\u2580"
    #define DOWN "\u2584"
    #define FULL "\u2588"
#endif

typedef struct Color {
    unsigned char R;
    unsigned char G;
    unsigned char B;
} Color;

void gotoxy(int x, int y);

void clrscr();

void esperar(int t);

void color_foreground(char *color);
void custom_foreground(Color color);
void color_background(char *color);
void custom_background(Color color);
void color_default();
void default_foreground();
void default_background();

unsigned char print_letra(char letra, unsigned char x, unsigned char y, Color color1, Color color2, Color color3);
void print_pochita(unsigned char x, unsigned char y);

#endif
