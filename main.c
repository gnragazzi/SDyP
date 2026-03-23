#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define TRUE 1
#define FALSE 0

int flip_bit_n(int numero, int bit);

int es_input_valido(char **argv, int argc, int *dimension, int *id_origen, int *id_destino) {
    if (argc != 4) {
        printf(
            "ERROR: debe ejecutar con los siguientes 3 parámetros: \n\tdimensión, \n\tid nodo origen, \n\tid nodo destino\n");
        return FALSE;
    }

    char *ptr_final;

    *dimension = (int) strtol(argv[1], &ptr_final, 10);

    if (argv[1] == ptr_final) {
        printf("Valor inválido\n");
        return FALSE;
    }

    *id_origen = (int) strtol(argv[2], &ptr_final, 10);
    if (argv[2] == ptr_final) {
        printf("Valor inválido\n");
        return FALSE;
    }

    *id_destino = (int) strtol(argv[3], &ptr_final, 10);
    if (argv[3] == ptr_final) {
        printf("Valor inválido\n");
        return FALSE;
    }


    if (*dimension < 0 || *id_origen < 0 || *id_destino < 0) {
        printf("ERROR: todos los valores deben ser enteros no-negativos\n");
        return FALSE;
    }

    int max_nodo = pow(2, *dimension);

    if (*id_origen >= max_nodo || *id_destino >= max_nodo) {
        printf("ERROR: el id de los nodos debe ser un valor entre 0 y %d\n", max_nodo - 1);
        return FALSE;
    }

    return TRUE;
}

int *asignar_memoria(int n, size_t tamaño) {
    void *temp = calloc(n, tamaño);
    if (temp == NULL) {
        printf("ERROR: problema en la asignación de memoria");
    }
    return temp;
}

char *convertir_int_a_binario(int n, int q, char *numero_binario) {
    numero_binario[q] = '\0';

    for (int i = 1; i <= q; i++) {
        char bit = (n & 1) == 1 ? '1' : '0';
        numero_binario[q - i] = bit;
        n >>= 1;
    }

    return numero_binario;
}

void imprimir_camino(int q, int nodo_destino, int *camino) {
    for (int j = 0; camino[j] != -1; j++) {
        char *numero_binario = (char *) asignar_memoria(q + 1, sizeof(char));
        convertir_int_a_binario(camino[j], q, numero_binario);
        printf("%d (%s)", camino[j], numero_binario);

        if (camino[j] != nodo_destino) printf(" --> ");

        free(numero_binario);
    }
    printf("\n");
}

void encontrar_camino(int q, int nodo_origen, int nodo_destino, int *camino) {
    int i = 0;
    camino[i] = nodo_origen;
    camino[i + 1] = -1;

    int distancia = nodo_origen ^ nodo_destino;

    for (int j = 0; j <= q && distancia > 0; j++) {
        int es_bit_diferente = distancia & 1;
        distancia >>= 1;
        int último_nodo = camino[i];

        if (es_bit_diferente) {
            camino[++i] = flip_bit_n(último_nodo, j);
            camino[i + 1] = -1;
        }
    }
}

int main(int argc, char **argv) {
    int q, nodo_origen, nodo_destino;

    if (es_input_valido(argv, argc, &q, &nodo_origen, &nodo_destino) != TRUE) {
        exit(-1);
    }

    int *camino = (int *) asignar_memoria(q + 2, sizeof(int));

    encontrar_camino(q, nodo_origen, nodo_destino, camino);

    imprimir_camino(q, nodo_destino, camino);

    free(camino);
    return 0;
}

int flip_bit_n(int numero, int n_bit) {
    return numero ^ (1 << n_bit);
}

