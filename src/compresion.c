#include "compresion.h"

void cargar_archivo_entrada(char *nombre, long int *tam_bytes, byte **buffer);
void crear_lista(Lista *lista, byte_doble *caracteres_distintos, elemento *tabla_frecuencias);
void crear_arbol(Lista *lista);
void add_ordenado(Lista *l, Nodo *n);
void inorden_codificar(direccion d, int nivel, elemento *tabla_frecuencias, byte_doble codigo);

void comprimir_archivo(char* nombre, byte imprimir) {

    //--------------------------------------------------------------//
    //                ENTRADA Y LECTURA DE LOS ARCHIVOS             //
    //--------------------------------------------------------------//
    
    byte *buffer_in;
    long int tam_bytes;

    //---- TODO medir tiempos

    // Abrir el archivo
    cargar_archivo_entrada(nombre, &tam_bytes, &buffer_in);

    //--------------------------------------------------------------//
    //                CONTAR FRECUENCIA DE LOS CARACTERES           //
    //--------------------------------------------------------------//

    elemento tabla_frecuencias[256];
    byte_doble caracteres_distintos = 0;
    for(int i=0; i<256; i++) {
        tabla_frecuencias[i].frecuencia = 0;
        tabla_frecuencias[i].tam_codigo = 0;
        tabla_frecuencias[i].codigo = 0;
        tabla_frecuencias[i].caracter = i;
    }
    for(int i=0; i<tam_bytes; i++) {
        tabla_frecuencias[buffer_in[i]].frecuencia++;
    }

    //--------------------------------------------------------------//
    //     CREAR LA LISTA Y UN ARREGLO QUE SERVIRÁ PARA IMPRIMIR    //
    //                  LA LISTA DE FRECUENCIAS                     //
    //--------------------------------------------------------------//

    Lista lista;
    initialize(&lista, sizeof(elemento));
    crear_lista(&lista, &caracteres_distintos, tabla_frecuencias);
    int tam_lista = size(&lista);

    //--------------------------------------------------------------//
    //               CREAR EL ÁRBOL A PARTIR DE LA LISTA            //
    //--------------------------------------------------------------//

    crear_arbol(&lista);

    //--------------------------------------------------------------//
    //              ESTABLECER LOS CÓDIGOS DE CARACTER              //
    //--------------------------------------------------------------//

    inorden_codificar(lista.frente, 0, tabla_frecuencias, 0);

    //--------------------------------------------------------------//
    //           OBTENER EL TAMAÑO DEL ARCHIVO DE SALIDA            //
    //--------------------------------------------------------------//

    long int tam_bytes_salida = 0;
    byte bits_sobrantes = 0;
    for(int i=0; i<256; i++) {
        if(tabla_frecuencias[i].frecuencia > 0) {
            tam_bytes_salida += tabla_frecuencias[i].frecuencia * tabla_frecuencias[i].tam_codigo;
        }
    }
    if((tam_bytes_salida % 8) != 0) {
        bits_sobrantes = 8 - (tam_bytes_salida%8);
        tam_bytes_salida = (tam_bytes_salida/8) + 1;
    } else
        tam_bytes_salida /= 8;
    
    //--------------------------------------------------------------//
    //                ESCRIBIR EN EL BUFFER DE SALIDA               //
    //--------------------------------------------------------------//

    byte *buffer_out;
    buffer_out = calloc(tam_bytes_salida, sizeof(byte));
    long int posicion_byte = 0;
    byte posicion_bit = 0;
    for(int i=0; i<tam_bytes; i++) {
        for(int j=0; j<tabla_frecuencias[buffer_in[i]].tam_codigo; j++) {
            byte bit_del_codigo = ((tabla_frecuencias[buffer_in[i]].codigo) >> j)&1;
            buffer_out[posicion_byte] |= (bit_del_codigo << posicion_bit);
            posicion_bit++;
            if(posicion_bit == 8) {
                posicion_bit = 0;
                posicion_byte++;
            }
        }
    } 

    //--------------------------------------------------------------//
    //                   CREAR EL ARCHIVO DE SALIDA                 //
    //--------------------------------------------------------------//

    // Abrir el archivo
    FILE *archivo_salida;
    archivo_salida = fopen("./files/compressed", "wb");
    if(!archivo_salida) {
        color_foreground("ROJO");
        printf("Error abriendo el archivo \"");
        color_foreground("ROJO CLARO");
        printf("%s", "./files/compressed");
        color_foreground("ROJO");
        printf("\"\n");

        esperar(2000);
        color_default();
        return;
    }

    byte_doble tam_nombre = strlen(nombre);

    Cabecera cabecera;

    memcpy(cabecera.magic, "HUF1", 4);
    cabecera.tam_nombre = tam_nombre;
    cabecera.tam_original = tam_bytes;
    cabecera.tam_comprimido = tam_bytes_salida;
    cabecera.bits_sobrantes = bits_sobrantes;
    cabecera.simbolos_diferentes = caracteres_distintos;

    fwrite(&cabecera, sizeof(Cabecera), 1, archivo_salida);
    fwrite(nombre, 1, tam_nombre, archivo_salida);
    for(int i = 0; i < 256; i++){
        if(tabla_frecuencias[i].frecuencia > 0) {
            fwrite(&i, sizeof(byte), 1, archivo_salida);
            fwrite(&tabla_frecuencias[i].frecuencia, sizeof(int), 1, archivo_salida);
        }
    }
    fwrite(buffer_out, sizeof(byte), tam_bytes_salida, archivo_salida);
    fclose(archivo_salida);

    destroy_arbol(lista.frente);
    lista.frente = NULL;
    lista.final = NULL;
    lista.tam_elemento = 0;
    lista.tam = 0;

    //--------------------------------------------------------------//
    //               IMPRIMIR LA TABLA DE FRECUENCIAS               //
    //--------------------------------------------------------------//

    if(imprimir) {
        FILE *archivo_tabla = fopen("./files/tabla.txt", "w");
        if(!archivo_tabla) {
            color_foreground("ROJO");
            printf("Error abriendo el archivo \"");
            color_foreground("ROJO CLARO");
            printf("./files/tabla.txt");
            color_foreground("ROJO");
            printf("\"\n");

            color_default();
            exit(1);
        }
        fprintf(archivo_tabla, "nombre del archivo: %s\n", nombre);
        fprintf(archivo_tabla, "tamanio del archivo: %ld\n", tam_bytes);
        fprintf(archivo_tabla, "tamanio del archivo comprimido: %ld\n", tam_bytes_salida);
        fprintf(archivo_tabla, "bits sobrantes: %d\n", bits_sobrantes);
        fprintf(archivo_tabla, "\n\nTABLA DE FRECUENCIAS (VALOR):\n");
        for(int i = 0; i < 256; i++){
            if(tabla_frecuencias[i].frecuencia > 0)
                fprintf(archivo_tabla, "%d:%d\n", i, tabla_frecuencias[i].frecuencia);
        }
        fprintf(archivo_tabla, "\n\nTABLA DE FRECUENCIAS (CARACTER):\n");
        for(int i = 0; i < 256; i++){
            if(tabla_frecuencias[i].frecuencia > 0) {
                fprintf(archivo_tabla, "%c:%d - ", i, tabla_frecuencias[i].frecuencia);
                for(int j = 0; j<tabla_frecuencias[i].tam_codigo; j++) {
                    fprintf(archivo_tabla, "%d", ((tabla_frecuencias[i].codigo)>>j)&1);
                }
                fprintf(archivo_tabla, "\n");
            }
        }
        fclose(archivo_tabla);
    }

}

void descomprimir_archivo() {

    //--------------------------------------------------------------//
    //                ENTRADA Y LECTURA DE LOS ARCHIVOS             //
    //--------------------------------------------------------------//
    
    byte *buffer_in;
    long int tam_bytes;

    cargar_archivo_entrada("compressed", &tam_bytes, &buffer_in);

    byte *puntero = buffer_in;

    Cabecera *cabecera = (Cabecera *)puntero;
    puntero += sizeof(Cabecera);

    if (memcmp(cabecera->magic, MAGIC, 4) != 0) {
        color_foreground("ROJO");
        printf("Archivo comprimido invalido\n");

        esperar(2000);
        color_default();
        return;
    }

    char nombre[256];
    memcpy(nombre, puntero, cabecera->tam_nombre);
    nombre[cabecera->tam_nombre] = '\0';
    puntero += cabecera->tam_nombre;

    elemento tabla_frecuencias[256];
    byte_doble caracteres_distintos = 0;
    for(int i=0; i<256; i++) {
        tabla_frecuencias[i].frecuencia = 0;
        tabla_frecuencias[i].tam_codigo = 0;
        tabla_frecuencias[i].codigo = 0;
        tabla_frecuencias[i].caracter = i;
    }

    for(int i=0; i<cabecera->simbolos_diferentes; i++) {
        byte caracter;
        memcpy(&caracter, puntero, sizeof(byte));
        puntero += sizeof(byte);

        int frecuencia;
        memcpy(&frecuencia, puntero, sizeof(int));
        puntero += sizeof(int);
        
        tabla_frecuencias[caracter].caracter = caracter;
        tabla_frecuencias[caracter].codigo = 0;
        tabla_frecuencias[caracter].frecuencia = frecuencia;
        tabla_frecuencias[caracter].tam_codigo = 0;
    }

    //--------------------------------------------------------------//
    //     CREAR LA LISTA Y UN ARREGLO QUE SERVIRÁ PARA IMPRIMIR    //
    //                  LA LISTA DE FRECUENCIAS                     //
    //--------------------------------------------------------------//

    Lista lista;
    initialize(&lista, sizeof(elemento));
    crear_lista(&lista, &caracteres_distintos, tabla_frecuencias);
    int tam_lista = size(&lista);

    //--------------------------------------------------------------//
    //               CREAR EL ÁRBOL A PARTIR DE LA LISTA            //
    //--------------------------------------------------------------//

    crear_arbol(&lista);

    //--------------------------------------------------------------//
    //              ESTABLECER LOS CÓDIGOS DE CARACTER              //
    //--------------------------------------------------------------//

    inorden_codificar(lista.frente, 0, tabla_frecuencias, 0);

    //--------------------------------------------------------------//
    //                ESCRIBIR EN EL BUFFER DE SALIDA               //
    //--------------------------------------------------------------//
    byte *buffer_out;
    buffer_out = calloc(cabecera->tam_original, sizeof(byte));
    long int bytes_escritos = 0;
    byte posicion_bit = 0;

    direccion nodo = lista.frente;
    while(bytes_escritos < cabecera->tam_original) {
        if(puntero[0]&(1 << posicion_bit)) {
            nodo = nodo->rama_der;
        } else {
            nodo = nodo->rama_izq;
        }
        if((nodo->rama_izq == NULL) && (nodo->rama_der == NULL)) {
            buffer_out[bytes_escritos] = nodo->e->caracter;
            bytes_escritos++;
            nodo = lista.frente;
        }
        posicion_bit++;
        if(posicion_bit == 8) {
            posicion_bit = 0;
            puntero += sizeof(byte);
        }
    }

    //--------------------------------------------------------------//
    //                   CREAR EL ARCHIVO DE SALIDA                 //
    //--------------------------------------------------------------//
    
    FILE *archivo_salida;
    char nombre_salida[256] = "./files/_\0";
    strcat(nombre_salida, nombre);
    // Abrir el archivo
    archivo_salida = fopen(nombre_salida, "wb");
    if(!archivo_salida) {
        color_foreground("ROJO");
        printf("Error abriendo el archivo \"");
        color_foreground("ROJO CLARO");
        printf("%s", nombre_salida);
        color_foreground("ROJO");
        printf("\"\n");

        esperar(2000);
        color_default();
        return;
    }
    fwrite(buffer_out, sizeof(byte), cabecera->tam_original, archivo_salida);
    fclose(archivo_salida);
    destroy_arbol(lista.frente);
    lista.frente = NULL;
    lista.final = NULL;
    lista.tam_elemento = 0;
    lista.tam = 0;

}

void cargar_archivo_entrada(char *nombre, long int *tam_bytes, byte **buffer) {
    char nombre_entrada[256] = "./files/\0";
    strcat(nombre_entrada, nombre);

    FILE *archivo;
    archivo = fopen(nombre_entrada, "rb");
    if(!archivo) {
        color_foreground("ROJO");
        printf("Error abriendo el archivo \"");
        color_foreground("ROJO CLARO");
        printf("%s", nombre_entrada);
        color_foreground("ROJO");
        printf("\"\n");

        color_default();
        exit(1);
    }
    
    // Obtener el tamaño del archivo
    fseek(archivo, 0, SEEK_END);
    *tam_bytes = ftell(archivo);
    rewind(archivo);

    // Almacenar los datos del archivo en un buffer
    *buffer = (byte *) malloc((*tam_bytes) * sizeof(byte));
    fread(*buffer, *tam_bytes, 1, archivo);
    fclose(archivo);
}

void crear_lista(Lista *lista, byte_doble *caracteres_distintos, elemento *tabla_frecuencias) {
    for(int i=0; i<256; i++) {
        if(tabla_frecuencias[i].frecuencia > 0) {
            (*caracteres_distintos)++;
            Nodo *aux = malloc(sizeof(Nodo));
            aux->e = malloc(lista->tam_elemento);
            memcpy(aux->e, &tabla_frecuencias[i], lista->tam_elemento);

            aux->rama_der = NULL;
            aux->rama_izq = NULL;
            aux->anterior = NULL;
            aux->siguiente = NULL;
            add_ordenado(lista, aux);
        }
    }
}

void crear_arbol(Lista *lista) {
    while(size(lista) > 1) {
        direccion izq = dequeue(lista);
        direccion der = dequeue(lista);

        Nodo *nuevo = malloc(sizeof(Nodo));
        nuevo->e = malloc(lista->tam_elemento);
        nuevo->e->frecuencia = izq->e->frecuencia + der->e->frecuencia;
        nuevo->anterior = NULL;
        nuevo->siguiente = NULL;
        nuevo->rama_izq = izq;
        nuevo->rama_der = der;

        add_ordenado(lista, nuevo);
    }
}

void add_ordenado(Lista *l, Nodo *n) {
    Nodo *aux = l->frente;
    while(aux != NULL) {
        if(n->e->frecuencia < aux->e->frecuencia) {
            n->siguiente = aux;
            n->anterior = aux->anterior;

            if(aux->anterior != NULL)
                aux->anterior->siguiente = n;
            else
                l->frente = n;
            aux->anterior = n;
            l->tam++;
            return;
        }
        aux = aux->siguiente;
    }

    n->siguiente = NULL;
    n->anterior = l->final;

    if(l->tam == 0)
        l->frente = n;
    else {
        l->final->siguiente = n;
    }
    l->final = n;
    l->tam++;
}

void inorden_codificar(direccion d, int nivel, elemento *tabla_frecuencias, byte_doble codigo) {
    if((d->rama_izq == NULL) && (d->rama_der == NULL)) {
        d->e->codigo = codigo;
        d->e->tam_codigo = nivel;
        tabla_frecuencias[d->e->caracter] = *d->e;
        return;
    }
    if(d->rama_izq != NULL)
        inorden_codificar(d->rama_izq, nivel+1, tabla_frecuencias, codigo);
    if(d->rama_der != NULL) {
        inorden_codificar(d->rama_der, nivel+1, tabla_frecuencias, codigo|(1<<nivel));
    }
}
