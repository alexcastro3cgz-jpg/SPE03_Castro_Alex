/*
 * ITID452 - Sistemas Operativos
 * Taller de Algoritmos de Planificacion de CPU (SPE03)
 * Algoritmo: Shortest Job First (SJF) - No Apropiativo
 * Estudiante: Alex Stiven Castro Chavez
 *
 * Compilacion sin advertencias:
 *   gcc -Wall -Wextra -o sjf sjf.c
 */

#include <stdio.h>

#define MAX_PROCESOS 10
#define MAX_NOMBRE 16
#define MAX_GANTT (MAX_PROCESOS * 2)

/* Lee la cantidad de procesos y sus datos (nombre, llegada y rafaga).
 * Retorna 1 si la lectura es valida, o 0 en caso de error. */
static int leer_procesos(int *n,
                         char nombre[][MAX_NOMBRE],
                         int llegada[],
                         int rafaga[],
                         int terminado[]) {
    int cantidad = 0;

    printf("=============================================================\n");
    printf("  Planificador de CPU: SJF (Shortest Job First No Apropiativo)\n");
    printf("=============================================================\n\n");

    printf("Ingrese el numero de procesos (1 a %d): ", MAX_PROCESOS);
    if (scanf("%d", &cantidad) != 1 || cantidad < 1 || cantidad > MAX_PROCESOS) {
        fprintf(stderr,
                "Error: n debe ser un numero entero entre 1 y %d.\n",
                MAX_PROCESOS);
        return 0;
    }

    printf("\nIngrese proceso, llegada (TL >= 0) y rafaga (R > 0), ordenados por llegada:\n");
    for (int i = 0; i < cantidad; i++) {
        printf("Proceso %d (ej. P%d 0 5): ", i + 1, i + 1);
        if (scanf("%15s %d %d", nombre[i], &llegada[i], &rafaga[i]) != 3) {
            fprintf(stderr,
                    "Error: entrada invalida para el proceso %d.\n",
                    i + 1);
            return 0;
        }
        if (llegada[i] < 0 || rafaga[i] <= 0) {
            fprintf(stderr,
                    "Error: llegada debe ser >= 0 y rafaga debe ser > 0.\n");
            return 0;
        }
        terminado[i] = 0;
    }

    *n = cantidad;
    return 1;
}

/* Ejecuta el algoritmo SJF no apropiativo aplicando las convenciones 4.2:
 *  1. Desempates: menor rafaga; si empatan, menor llegada (TL); si persiste,
 *     orden en la tabla de entrada.
 *  2. Cambio de contexto igual a 0.
 *  3. CPU ociosa si no hay procesos listos hasta la llegada del siguiente.
 *  4. Tiempos enteros no negativos y rafagas conocidas de antemano. */
static void planificar_sjf(int n,
                           const int llegada[],
                           const int rafaga[],
                           int inicio[],
                           int fin[],
                           int retorno[],
                           int espera[],
                           int respuesta[],
                           int terminado[],
                           int gantt_proc[],
                           int gantt_inicio[],
                           int gantt_fin[],
                           int *gantt_len) {
    int tiempo = 0;
    int completados = 0;
    int bloques = 0;

    while (completados < n) {
        int p = -1;

        for (int i = 0; i < n; i++) {
            if (!terminado[i] && llegada[i] <= tiempo) {
                if (p == -1 ||
                    rafaga[i] < rafaga[p] ||
                    (rafaga[i] == rafaga[p] && llegada[i] < llegada[p])) {
                    p = i;
                }
            }
        }

        /* Manejo de CPU ociosa cuando ningun proceso ha llegado todavia */
        if (p == -1) {
            int siguiente_llegada = -1;
            for (int i = 0; i < n; i++) {
                if (!terminado[i]) {
                    if (siguiente_llegada == -1 || llegada[i] < siguiente_llegada) {
                        siguiente_llegada = llegada[i];
                    }
                }
            }

            if (bloques < MAX_GANTT) {
                gantt_proc[bloques] = -1;
                gantt_inicio[bloques] = tiempo;
                gantt_fin[bloques] = siguiente_llegada;
                bloques++;
            }

            tiempo = siguiente_llegada;
            continue;
        }

        /* Ejecucion completa del proceso seleccionado (no apropiativo) */
        inicio[p] = tiempo;
        fin[p] = inicio[p] + rafaga[p];
        retorno[p] = fin[p] - llegada[p];
        espera[p] = retorno[p] - rafaga[p];
        respuesta[p] = inicio[p] - llegada[p];

        if (bloques < MAX_GANTT) {
            gantt_proc[bloques] = p;
            gantt_inicio[bloques] = inicio[p];
            gantt_fin[bloques] = fin[p];
            bloques++;
        }

        tiempo = fin[p];
        terminado[p] = 1;
        completados++;
    }

    *gantt_len = bloques;
}

/* Imprime el diagrama de Gantt, la tabla de metricas y los promedios. */
static void imprimir_resultados(int n,
                                char nombre[][MAX_NOMBRE],
                                const int llegada[],
                                const int rafaga[],
                                const int inicio[],
                                const int fin[],
                                const int retorno[],
                                const int espera[],
                                const int respuesta[],
                                const int gantt_proc[],
                                const int gantt_inicio[],
                                const int gantt_fin[],
                                int gantt_len) {
    double suma_retorno = 0.0;
    double suma_espera = 0.0;
    double suma_respuesta = 0.0;

    printf("\nDiagrama de Gantt:\n");
    for (int i = 0; i < gantt_len; i++) {
        if (i > 0) {
            printf(" ");
        }
        if (gantt_proc[i] == -1) {
            printf("IDLE[%d-%d]", gantt_inicio[i], gantt_fin[i]);
        } else {
            printf("%s[%d-%d]", nombre[gantt_proc[i]], gantt_inicio[i], gantt_fin[i]);
        }
    }
    printf("\n");

    printf("\nTabla de metricas:\n");
    printf("%-10s %6s %6s %8s %8s %8s %8s %8s\n",
           "Proceso", "TL", "R", "Inicio", "Fin(TF)", "TR", "TE", "TResp");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-10s %6d %6d %8d %8d %8d %8d %8d\n",
               nombre[i],
               llegada[i],
               rafaga[i],
               inicio[i],
               fin[i],
               retorno[i],
               espera[i],
               respuesta[i]);
        suma_retorno += retorno[i];
        suma_espera += espera[i];
        suma_respuesta += respuesta[i];
    }

    printf("--------------------------------------------------------------------\n");
    printf("\nPromedios:\n");
    printf("Retorno promedio (TR):      %.2f\n", suma_retorno / n);
    printf("Espera promedio (TE):       %.2f\n", suma_espera / n);
    printf("Respuesta promedio (TResp): %.2f\n", suma_respuesta / n);
}

int main(void) {
    int n = 0;
    char nombre[MAX_PROCESOS][MAX_NOMBRE];
    int llegada[MAX_PROCESOS];
    int rafaga[MAX_PROCESOS];
    int inicio[MAX_PROCESOS];
    int fin[MAX_PROCESOS];
    int retorno[MAX_PROCESOS];
    int espera[MAX_PROCESOS];
    int respuesta[MAX_PROCESOS];
    int terminado[MAX_PROCESOS];

    int gantt_proc[MAX_GANTT];
    int gantt_inicio[MAX_GANTT];
    int gantt_fin[MAX_GANTT];
    int gantt_len = 0;

    if (!leer_procesos(&n, nombre, llegada, rafaga, terminado)) {
        return 1;
    }

    planificar_sjf(n,
                   llegada,
                   rafaga,
                   inicio,
                   fin,
                   retorno,
                   espera,
                   respuesta,
                   terminado,
                   gantt_proc,
                   gantt_inicio,
                   gantt_fin,
                   &gantt_len);

    imprimir_resultados(n,
                        nombre,
                        llegada,
                        rafaga,
                        inicio,
                        fin,
                        retorno,
                        espera,
                        respuesta,
                        gantt_proc,
                        gantt_inicio,
                        gantt_fin,
                        gantt_len);

    return 0;
}
