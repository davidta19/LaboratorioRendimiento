/**************************************************************************************
 * Fecha:11/09/2025
 * Autor: David Tobar Artunduaga
 * Materia: Sistemas Operativos
 * Tema: Teoría del rendimiento
 * Objetivo: Hacer una metodología para la implementación de la multiplicación de matrices.
 * La idea principal, es construir paso a paso la implementación para hacer uso de la
 * biblioteca PTHREAD. Se implementa el Algoritmo Clásico de multiplicación de matrices, para
 * matrices cuadradas, es decir, la dimensión de filas es igual a la de columnas.
 * A continuación se describen los paso
 *  - Reserva de memoria
 *      - Creación de punteros para matrices del tipo doble
 *      - Asignación de memoria
 *      - Ingreso de argumentos de entrada (Dimensión matriz, número de hilos)
 *      - Validación argumentos de entrada
 *      - Inicializar las matrices
 *      - Imprimir las matrices
 *      - Función para inicializar las matrices
 *      - Función para imprimir las matrices
 *      - Algoritmo clásico de multiplicación matrices
 *  - Se verifica el resultado
 *      - Función para multiplicación las matrices
 *      - Declaración vector de hilos
 *      - Creación de hilos según tamaño de vector de hilos
 *      - Crear estructura de datos que encapsule los argumentos de entrada de la función MM
 * Implementación de paralelismo: resolución de la multiplicación de matrices
 *  - Se crea el vector de hilos
 *  - Se tiene pendiente la exclusión de los hilos
 *  - Se pasa a globales las matrices
 *  - Encapsular los datos para enviarlos a la función MxM
 *  - Se desencapsulan los datos dentro de la función MxM (descomprimen)
*************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "modulo.h"


int main(int argc, char *argv[]) {
    // Se valida que el programa reciba al menos 2 argumentos:
    // 1) el ejecutable, 2) la dimensión de la matriz.
    if(argc <= 2){
        printf("Numero de argumentos incorrectos\n");
        printf("\n\tUso: ejecutable.exe DIM\n");
        return -1; // Sale con error
    }

    // Se convierte el segundo argumento a entero (dimensión N de la matriz)
    int N = (int) atof(argv[1]);

    // Validación: la dimensión debe ser mayor que 0
    if(N <= 0){
        printf("\nValores deben ser mayores que cero\n");
        return -1; // Sale con error
    };

    // Reserva dinámica de memoria para las matrices:
    // mA y mB se inicializan, mC se inicializa con ceros (calloc).
    mA = (double *) malloc(N * N * sizeof(double));
    mB = (double *) malloc(N * N * sizeof(double));
    mC = (double *) calloc(N * N, sizeof(double));

    /** Se inicializan las matrices mA y mB con valores definidos
        (la función iniMatriz se encarga de llenarlas) **/
    iniMatriz(N, mA, mB);

    // Se imprimen las matrices iniciales si N < 9 (la función lo valida)
    imprMatrices(N, mA);
    imprMatrices(N, mB);

    // Marca de tiempo inicial
    InicioMuestra();

    // Se realiza la multiplicación de matrices 
    multimatrizclasica(mA, mB, mC, N);

    // Marca de tiempo final y cálculo del tiempo de ejecución
    FinMuestra();

    // Se imprime la matriz resultante 
    imprMatrices(N, mC);

    printf("\n\tFin del programa.............!\n");

    // Se libera la memoria dinámica reservada
    free(mA);
    free(mB);
    free(mC);

    return 0; // Fin del programa
}
