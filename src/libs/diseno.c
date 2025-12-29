#include "diseno.h"

#ifdef _WIN32
    char char_up[2] = {223, '\0'};
    char char_down[2] = {220, '\0'};
    char char_full[2] = {219, '\0'};

    void gotoxy(int x, int y) {
        COORD pos = {x, y};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    }

    void clrscr() {
        system("cls");
    }

    void esperar(int t) {
        Sleep(t);
    }
#elif __linux__
    void gotoxy(int x, int y){
        printf("%c[%d;%df",0x1B,y+1,x+1);
    }

    void clrscr() {
        system("clear");
        printf("\033[2J");
    }
    
    void esperar(int t){
        usleep(t*1000);
    }
#endif

void color_foreground(char *color) {
    if(strcmp(color, "NEGRO") == 0) {
        printf("\033[30m");
    }
    else if(strcmp(color, "ROJO") == 0) {
        printf("\033[31m");
    }
    else if(strcmp(color, "VERDE") == 0) {
        printf("\033[32m");
    }
    else if(strcmp(color, "AMARILLO") == 0) {
        printf("\033[33m");
    }
    else if(strcmp(color, "AZUL") == 0) {
        printf("\033[34m");
    }
    else if(strcmp(color, "MORADO") == 0) {
        printf("\033[35m");
    }
    else if(strcmp(color, "CIAN") == 0) {
        printf("\033[36m");
    }
    else if(strcmp(color, "GRIS CLARO") == 0) {
        printf("\033[37m");
    }
    if(strcmp(color, "GRIS") == 0) {
        printf("\033[90m");
    }
    else if(strcmp(color, "ROJO CLARO") == 0) {
        printf("\033[91m");
    }
    else if(strcmp(color, "VERDE CLARO") == 0) {
        printf("\033[92m");
    }
    else if(strcmp(color, "AMARILLO CLARO") == 0) {
        printf("\033[93m");
    }
    else if(strcmp(color, "AZUL CLARO") == 0) {
        printf("\033[94m");
    }
    else if(strcmp(color, "MORADO CLARO") == 0) {
        printf("\033[95m");
    }
    else if(strcmp(color, "CIAN CLARO") == 0) {
        printf("\033[96m");
    }
    else if(strcmp(color, "BLANCO") == 0) {
        printf("\033[97m");
    }
}

void custom_foreground(Color color) {
    printf("\033[38;2;%d;%d;%dm", color.R, color.G, color.B);
}

void color_background(char *color) {
    if(strcmp(color, "NEGRO") == 0) {
        printf("\033[40m");
    }
    else if(strcmp(color, "ROJO") == 0) {
        printf("\033[41m");
    }
}

void custom_background(Color color) {
    printf("\033[48;2;%d;%d;%dm", color.R, color.G, color.B);
}

void color_default() {
    printf("\033[0m");
}

void default_foreground() {
    printf("\033[39m");
}

void default_background() {
    printf("\033[49m");
}

unsigned char print_letra(char letra, unsigned char x, unsigned char y, Color color1, Color color2, Color color3) {
    gotoxy(x, y);
    if(letra == 'A') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", DOWN, UP, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s%s%s", FULL, UP, UP, UP, FULL);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s   %s", UP, UP);
        return x+6;
    } else if(letra == 'B') {
        custom_foreground(color1);
        printf("%s%s%s%s", FULL, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s%s", FULL, UP, UP, DOWN);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s  %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+5;
    } else if(letra == 'C') {
        custom_foreground(color1);
        printf("%s%s%s%s", DOWN, UP, UP, UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x+1, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+5;
    } else if(letra == 'D') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", FULL, UP, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+4, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x+4, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s%s", UP, UP, UP, UP);
        return x+6;
    } else if(letra == 'E') {
        custom_foreground(color1);
        printf("%s%s%s%s", FULL, UP, UP, UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s", FULL, UP, UP);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s%s", UP, UP, UP, UP);
        return x+5;
    } else if(letra == 'F') {
        custom_foreground(color1);
        printf("%s%s%s%s", FULL, UP, UP, UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s", FULL, UP, UP);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s", UP);
        return x+5;
    } else if(letra == 'G') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", DOWN, UP, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        custom_foreground(color2);
        default_background();
        gotoxy(x+2, y+2);
        printf("%s%s%s", DOWN, DOWN, DOWN);
        custom_foreground(color3);
        default_background();
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x+1, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+6;
    } else if(letra == 'H') {
        custom_foreground(color1);
        printf("%s   %s", FULL, FULL);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s%s%s", FULL, UP, UP, UP, FULL);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s   %s", UP, UP);
        return x+6;
    } else if(letra == 'I') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", UP, UP, FULL, UP, UP);
        custom_background(color2);
        gotoxy(x+2, y+1);
        printf("%s", UP);
        gotoxy(x+2, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x+2, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s%s%s", UP, UP, UP, UP, UP);
        return x+6;
    } else if(letra == 'J') {
        custom_foreground(color1);
        printf(" %s%s%s", UP, UP, FULL);
        custom_background(color2);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s  %s", FULL, FULL);
        gotoxy(x, y+4);
        printf(" %s%s", UP, UP);
        return x+5;
    } else if(letra == 'K') {
        custom_foreground(color1);
        printf("%s  %s", FULL, FULL);
        gotoxy(x+2, y+1);
        printf("%s", UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        custom_foreground(color2);
        default_background();
        gotoxy(x+1, y+1);
        printf("%s", DOWN);
        gotoxy(x, y+2);
        printf("%s %s%s", FULL, UP, DOWN);
        custom_foreground(color3);
        default_background();
        gotoxy(x, y+3);
        printf("%s  %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s  %s", UP, UP);
        return x+5;
    } else if(letra == 'L') {
        custom_foreground(color1);
        printf("%s", FULL);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s", FULL);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s%s", UP, UP, UP, UP);
        return x+5;
    } else if(letra == 'M') {
        custom_foreground(color1);
        printf("%s%s   %s%s", FULL, DOWN, DOWN, FULL);
        gotoxy(x+2, y+1);
        printf("%s %s", UP, UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+6, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+1);
        custom_foreground(color2);
        default_background();
        printf("%s", DOWN);
        gotoxy(x, y+2);
        printf("%s     %s", FULL, FULL);
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s     %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s     %s", UP, UP);
        return x+8;
    } else if(letra == 'N') {
        custom_foreground(color1);
        printf("%s    %s", FULL, FULL);
        gotoxy(x+1, y+1);
        printf("%s", UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+5, y+1);
        printf("%s", UP);
        custom_foreground(color2);
        default_background();
        gotoxy(x+2, y+1);
        printf("%s", DOWN);
        gotoxy(x, y+2);
        printf("%s  %s%s%s", FULL, UP, DOWN, FULL);
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s    %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s    %s", UP, UP);
        return x+7;
    } else if(letra == 'O') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", DOWN, UP, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+4, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x+1, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+6;
    } else if(letra == 'P') {
        custom_foreground(color1);
        printf("%s%s%s%s", FULL, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        default_background();
        custom_foreground(color2);
        gotoxy(x, y+2);
        printf("%s%s%s", FULL, UP, UP);
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s", UP);
        return x+5;
    } else if(letra == 'Q') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", DOWN, UP, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+4, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s %s%s%s", FULL, UP, DOWN, FULL);
        gotoxy(x+1, y+4);
        printf("%s%s%s%s", UP, UP, UP, UP);
        return x+6;
    } else if(letra == 'R') {
        custom_foreground(color1);
        printf("%s%s%s%s", FULL, UP, UP, DOWN);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        custom_foreground(color2);
        default_background();
        gotoxy(x+1, y+2);
        printf("%s%s%s", UP, UP, DOWN);
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s  %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s  %s", UP, UP);
        return x+5;
    } else if(letra == 'S') {
        custom_foreground(color1);
        printf("%s%s%s%s", DOWN, UP, UP, UP);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        custom_foreground(color2);
        default_background();
        gotoxy(x+1, y+2);
        printf("%s%s%s", UP, UP, DOWN);
        default_background();
        custom_foreground(color3);
        gotoxy(x+3, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+5;
    } else if(letra == 'T') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", UP, UP, FULL, UP, UP);
        custom_background(color2);
        gotoxy(x+2, y+1);
        printf("%s", UP);
        gotoxy(x+2, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x+2, y+3);
        printf("%s", FULL);
        gotoxy(x+2, y+4);
        printf("%s", UP);
        return x+6;
    } else if(letra == 'U') {
        custom_foreground(color1);
        printf("%s   %s", FULL, FULL);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+4, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x+1, y+4);
        printf("%s%s%s", UP, UP, UP);
        return x+6;
    } else if(letra == 'V') {
        custom_foreground(color1);
        printf("%s   %s", FULL, FULL);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+4, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+4, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x+1, y+3);
        printf("%s %s", FULL, FULL);
        gotoxy(x+2, y+4);
        printf("%s", UP);
        return x+6;
    } else if(letra == 'W') {
        custom_foreground(color1);
        printf("%s     %s", FULL, FULL);
        custom_background(color2);
        gotoxy(x, y+1);
        printf("%s", UP);
        gotoxy(x+6, y+1);
        printf("%s", UP);
        gotoxy(x, y+2);
        printf(" ");
        gotoxy(x+6, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x+1, y+3);
        printf("%s %s %s", FULL, FULL, FULL);
        gotoxy(x+2, y+4);
        printf("%s %s", UP, UP);
        return x+8;
    } else if(letra == 'X') {
        custom_foreground(color1);
        printf("%s   %s", FULL, FULL);
        gotoxy(x+1, y+1);
        printf("%s %s", UP, UP);
        custom_foreground(color2);
        default_background();
        gotoxy(x+2, y+1);
        printf("%s", DOWN);
        gotoxy(x+1, y+2);
        printf("%s %s", FULL, FULL);
        default_background();
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s   %s", FULL, FULL);
        gotoxy(x, y+4);
        printf("%s   %s", UP, UP);
        return x+6;
    } else if(letra == 'Y') {
        custom_foreground(color1);
        printf("%s   %s", FULL, FULL);
        custom_background(color2);
        gotoxy(x+1, y+1);
        printf("%s", UP);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        gotoxy(x+2, y+2);
        printf(" ");
        default_background();
        custom_foreground(color3);
        gotoxy(x+2, y+3);
        printf("%s", FULL);
        gotoxy(x+2, y+4);
        printf("%s", UP);
        return x+6;
    } else if(letra == 'Z') {
        custom_foreground(color1);
        printf("%s%s%s%s%s", UP, UP, UP, UP, FULL);
        gotoxy(x+3, y+1);
        printf("%s", UP);
        custom_foreground(color2);
        default_background();
        gotoxy(x+2, y+1);
        printf("%s", DOWN);
        gotoxy(x+1, y+2);
        printf("%s%s", DOWN, UP);
        custom_foreground(color3);
        default_background();
        gotoxy(x, y+3);
        printf("%s", FULL);
        gotoxy(x, y+4);
        printf("%s%s%s%s%s", UP, UP, UP, UP, UP);
        return x+6;
    } else if(letra == '.') {
        custom_foreground(color3);
        gotoxy(x, y+3);
        printf("%s%s", DOWN, DOWN);
        gotoxy(x, y+4);
        printf("%s%s", UP, UP);
        return x+3;
    }
}

void print_pochita(unsigned char x, unsigned char y) {
    Color negro = {28, 28, 28};
    Color gris_oscuro = {64, 64, 64};
    Color gris_claro = {128, 128, 128};
    Color naranja = {218, 117, 63};
    Color naranja_oscuro = {139, 60, 53};
    Color blanco = {255, 255, 255};
    Color rosa = {206, 77, 124};
    
    gotoxy(x+2, y);
    custom_foreground(negro);
    printf("%s %s %s        %s", DOWN, DOWN, DOWN, DOWN);
    custom_background(gris_oscuro);
    printf("%s%s%s%s%s%s%s%s%s", UP, UP, UP, UP, UP, UP, UP, UP, FULL);
    default_background();
    printf("  %s", DOWN);
    custom_background(gris_claro);
    printf("%s%s", UP, FULL);

    gotoxy(x+1, y+1);
    default_background();
    printf("%s%s", DOWN, FULL);
    custom_background(gris_claro);
    printf("%s%s%s%s", UP, UP, FULL, FULL);
    default_background();
    printf("%s%s%s %s%s%s%s", DOWN, FULL, DOWN, DOWN, DOWN, DOWN, FULL);
    custom_background(gris_oscuro);
    printf("%s%s%s", DOWN, DOWN, FULL);
    default_background();
    printf("%s%s%s", UP, UP, FULL);
    custom_background(gris_oscuro);
    printf(" %s", DOWN);
    default_background();
    printf("%s%s  %s%s%s", UP, UP, UP, UP, FULL);

    gotoxy(x, y+2);
    printf("%s%s", UP, FULL);
    custom_background(gris_claro);
    printf("     %s%s", UP, FULL);
    custom_background(naranja);
    printf("%s%s      %s%s", UP, UP, UP, FULL);
    custom_background(gris_oscuro);
    printf("%s %s%s", UP, DOWN, FULL);
    default_background();
    printf("%s    %s%s", DOWN, DOWN, FULL);

    gotoxy(x, y+3);
    printf("%s%s%s", UP, FULL, FULL);
    custom_background(gris_claro);
    printf("%s   %s", DOWN, FULL);
    custom_background(naranja);
    printf("    %s%s%s", DOWN, FULL, FULL);
    custom_foreground(blanco);
    printf("%s ", DOWN);
    custom_foreground(negro);
    printf("%s", UP);
    custom_foreground(gris_oscuro);
    printf("%s", UP);
    custom_background(negro);
    printf("%s", UP);
    custom_foreground(negro);
    custom_background(naranja);
    printf("%s   %s%s%s%s", UP, UP, UP, UP, UP);
    custom_background(naranja_oscuro);
    printf(" %s", FULL);

    gotoxy(x+2, y+4);
    default_background();
    printf("%s%s%s%s%s", FULL, UP, FULL, FULL, FULL);
    custom_background(naranja);
    printf("     %s", UP);
    custom_background(blanco);
    printf("%s ", UP);
    custom_foreground(blanco);
    custom_background(naranja);
    printf("%s           ", UP);
    custom_foreground(negro);
    custom_background(naranja_oscuro);
    printf(" %s", FULL);
    custom_background(gris_oscuro);
    printf("%s", UP);
    default_background();
    printf("%s", DOWN);
    
    gotoxy(x+5, y+5);
    custom_background(rosa);
    printf("%s%s%s", FULL, DOWN, UP);
    custom_background(naranja);
    printf("%s%s%s                ", DOWN, DOWN, UP);
    custom_background(naranja_oscuro);
    printf(" %s", FULL);
    custom_background(gris_oscuro);
    printf("%s %s", DOWN, FULL);

    gotoxy(x+6, y+6);
    custom_background(rosa);
    printf("%s%s", FULL, DOWN);
    custom_background(naranja_oscuro);
    printf("%s", UP);
    custom_background(naranja);
    printf("                ");
    custom_foreground(naranja_oscuro);
    printf("%s%s", DOWN, FULL);
    custom_foreground(negro);
    custom_background(naranja_oscuro);
    printf("%s", DOWN);
    default_background();
    printf("%s%s", UP, FULL);
    custom_background(gris_oscuro);
    printf(" %s", FULL);

    gotoxy(x+7, y+7);
    default_background();
    printf("%s", UP);
    custom_background(naranja_oscuro);
    printf("%s ", DOWN);
    custom_foreground(naranja_oscuro);
    custom_background(naranja);
    printf("%s       ", DOWN);
    custom_foreground(negro);
    printf("%s", DOWN);
    custom_background(naranja_oscuro);
    printf("%s", UP);
    custom_foreground(naranja_oscuro);
    custom_background(naranja);
    printf("%s    %s%s", DOWN, FULL, FULL);
    custom_foreground(negro);
    default_background();
    printf("%s%s%s", FULL, DOWN, FULL);
    custom_background(gris_oscuro);
    printf(" %s", FULL);

    gotoxy(x+6, y+8);
    default_background();
    printf("%s", DOWN);
    custom_background(naranja_oscuro);
    printf("%s %s%s%s %s ", UP, FULL, DOWN, DOWN, FULL);
    custom_foreground(naranja);
    printf("%s", UP);
    custom_background(negro);
    printf("%s%s", UP, FULL);
    custom_foreground(naranja_oscuro);
    printf("%s %s%s", DOWN, FULL, FULL);
    custom_background(naranja);
    printf("%s%s%s%s%s", DOWN, DOWN, DOWN, DOWN, UP);
    custom_foreground(negro);
    custom_background(naranja_oscuro);
    printf("%s", UP);
    custom_background(gris_oscuro);
    printf("%s%s%s%s", DOWN, DOWN, DOWN, FULL);

    gotoxy(x+6, y+9);
    default_background();
    printf("%s%s%s   %s", UP, UP, UP, FULL);
    custom_background(naranja_oscuro);
    printf(" %s%s%s%s%s%s%s%s%s%s", DOWN, FULL, DOWN, DOWN, DOWN, DOWN, FULL, UP, UP, FULL);
    default_background();
    printf("%s%s", UP, UP);
    custom_background(naranja_oscuro);
    printf("%s  %s", DOWN, FULL);

    gotoxy(x+11, y+10);
    printf("%s%s", FULL, DOWN);
    default_background();
    printf("%s       %s", UP, UP);
    custom_background(naranja_oscuro);
    printf("%s%s", DOWN, FULL);
    default_background();
    printf("   %s", UP);
    custom_background(naranja_oscuro);
    printf("%s%s", DOWN, FULL);

    color_default();
}
