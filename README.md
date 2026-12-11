# SPE03_Castro_Alex — Planificador de CPU SJF (No Apropiativo)

Implementación en lenguaje **C** del algoritmo de planificación de CPU **Shortest Job First (SJF) no apropiativo**, desarrollada como parte del taller de planificación de CPU.

- **Asignatura:** ITID452 — Sistemas Operativos
- **Carrera:** Ingeniería en Tecnologías de la Información (Escuela Politécnica Nacional)
- **Estudiante:** Alex Stiven Castro Chávez
- **Docente:** Ing. José Naranjo
- **Algoritmo asignado:** 2 — Shortest Job First (SJF) No Apropiativo

---

## Estructura del repositorio

```text
SPE03_Castro_Alex/
├── sjf.c                              # Código fuente en C (arreglos simples)
├── .gitignore                         # Exclusión de binarios y archivos temporales
├── README.md                          # Documentación, compilación y salidas verificadas
└── casos_prueba/
    ├── ejemplo_modelo.txt             # Conjunto de referencia (Sección 5.1)
    ├── ejemplo_propio.txt             # Conjunto propio (Ficha Técnica, Tabla 1)
    └── ejemplo_comun.txt              # Conjunto comparativo común (Sección 5.2)
```

---

## Características y convenciones implementadas (Sección 4.2)

El programa `sjf.c` está construido exclusivamente con **arreglos simples** (sin estructuras dinámicas) y cumple todas las convenciones obligatorias de la guía:

1. **Rango de entrada:** solicita `n` entre `1` y `10` procesos y lee `nombre`, instante de llegada (`TL >= 0`) y ráfaga de CPU (`R > 0`), asumiendo entrada ordenada por llegada.
2. **Criterio SJF no apropiativo:** en cada decisión selecciona el proceso listo (`llegada <= tiempo`) no terminado con la **menor ráfaga total** y lo ejecuta sin interrupciones hasta completarse.
3. **Regla de desempates:** ante igual ráfaga se elige el proceso con menor instante de llegada (`TL`); si el empate persiste, se conserva el que aparece primero en la tabla de entrada.
4. **Cambio de contexto:** asumido igual a `0`.
5. **CPU ociosa:** cuando ningún proceso se encuentra listo en el instante actual, se registra el intervalo inactivo (`IDLE[t1-t2]`) y el reloj avanza automáticamente hasta la llegada del próximo proceso pendiente.
6. **Métricas y promedios:** imprime el diagrama de Gantt, la tabla por proceso (`Fin`, `Retorno`, `Espera`, `Respuesta`) y los promedios con **dos decimales**.

---

## Compilación y ejecución

### Compilación sin advertencias

En Linux / WSL / macOS:

```bash
gcc -Wall -Wextra -o sjf sjf.c
```

En Windows (MinGW-w64):

```powershell
gcc -Wall -Wextra -o sjf.exe sjf.c
```

Verificado con **0 advertencias** incluso bajo `-Wall -Wextra -Wpedantic` (`gcc 14.2.0`).

### Ejecución interactiva

```bash
./sjf
```

### Ejecución usando los archivos de prueba

```bash
./sjf < casos_prueba/ejemplo_modelo.txt
./sjf < casos_prueba/ejemplo_propio.txt
./sjf < casos_prueba/ejemplo_comun.txt
```

---

## Verificación de casos obligatorios

A continuación se presentan los resultados obtenidos al ejecutar `sjf.c` sobre los tres conjuntos exigidos en la guía. Todos los valores coinciden exactamente con la resolución manual de la ficha técnica y de la guía del taller.

### 1. Ejemplo modelo (Sección 5.1)

**Entrada (`casos_prueba/ejemplo_modelo.txt`):**

| Proceso | Llegada (TL) | Ráfaga (R) |
| :--- | :---: | :---: |
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

**Salida del programa:**

```text
Diagrama de Gantt:
P1[0-7] P3[7-8] P2[8-12] P4[12-16]

Tabla de metricas:
Proceso        TL      R   Inicio  Fin(TF)       TR       TE    TResp
--------------------------------------------------------------------
P1              0      7        0        7        7        0        0
P2              2      4        8       12       10        6        6
P3              4      1        7        8        4        3        3
P4              5      4       12       16       11        7        7
--------------------------------------------------------------------

Promedios:
Retorno promedio (TR):      8.00
Espera promedio (TE):       4.00
Respuesta promedio (TResp): 4.00
```

> Coincide 100 % con la sección 5.1 de la guía (Retorno: `8.00`, Espera: `4.00`, Respuesta: `4.00`). Se verifica el desempate entre `P2` y `P4` en `t = 8` (ambos con `R = 4`, gana `P2` por `TL = 2 < 5`).

---

### 2. Ejemplo propio (Ficha Técnica, Tablas 1 y 2)

**Entrada (`casos_prueba/ejemplo_propio.txt`):**

| Proceso | Llegada (TL) | Ráfaga (R) |
| :--- | :---: | :---: |
| P1 | 0 | 6 |
| P2 | 1 | 4 |
| P3 | 2 | 2 |
| P4 | 4 | 4 |
| P5 | 5 | 1 |

**Salida del programa:**

```text
Diagrama de Gantt:
P1[0-6] P5[6-7] P3[7-9] P2[9-13] P4[13-17]

Tabla de metricas:
Proceso        TL      R   Inicio  Fin(TF)       TR       TE    TResp
--------------------------------------------------------------------
P1              0      6        0        6        6        0        0
P2              1      4        9       13       12        8        8
P3              2      2        7        9        7        5        5
P4              4      4       13       17       13        9        9
P5              5      1        6        7        2        1        1
--------------------------------------------------------------------

Promedios:
Retorno promedio (TR):      8.00
Espera promedio (TE):       4.60
Respuesta promedio (TResp): 4.60
```

> Coincide 100 % con la resolución manual paso a paso de la ficha técnica (Retorno: `8.00`, Espera: `4.60`, Respuesta: `4.60`). En `t = 9`, el empate entre `P2 (TL=1, R=4)` y `P4 (TL=4, R=4)` se resuelve correctamente a favor de `P2`.

---

### 3. Ejemplo comparativo común (Sección 5.2 / Ficha Técnica, Tablas 3 y 4)

**Entrada (`casos_prueba/ejemplo_comun.txt`):**

| Proceso | Llegada (TL) | Ráfaga (R) |
| :--- | :---: | :---: |
| P1 | 0 | 6 |
| P2 | 2 | 2 |
| P3 | 3 | 8 |
| P4 | 5 | 3 |
| P5 | 7 | 4 |

**Salida del programa:**

```text
Diagrama de Gantt:
P1[0-6] P2[6-8] P4[8-11] P5[11-15] P3[15-23]

Tabla de metricas:
Proceso        TL      R   Inicio  Fin(TF)       TR       TE    TResp
--------------------------------------------------------------------
P1              0      6        0        6        6        0        0
P2              2      2        6        8        6        4        4
P3              3      8       15       23       20       12       12
P4              5      3        8       11        6        3        3
P5              7      4       11       15        8        4        4
--------------------------------------------------------------------

Promedios:
Retorno promedio (TR):      9.20
Espera promedio (TE):       4.60
Respuesta promedio (TResp): 4.60
```

> Coincide 100 % con la resolución manual del ejemplo comparativo común (Retorno: `9.20`, Espera: `4.60`, Respuesta: `4.60`). Se evidencia cómo SJF prioriza los trabajos cortos (`P2`, `P4`, `P5`) mientras posterga el proceso largo `P3 (R = 8)` hasta el final (`TE = 12`).

---

## Verificación adicional de casos borde

Se comprobó además el manejo de **CPU ociosa** y **empate simultáneo en ráfaga y llegada** con la entrada `P1(2, 3)`, `P2(10, 4)`, `P3(10, 4)`:

- **Gantt obtenido:** `IDLE[0-2] P1[2-5] IDLE[5-10] P2[10-14] P3[14-18]`
- **Resultado:** los tramos ociosos avanzan el reloj sin bloqueos y el empate total entre `P2` y `P3` respeta el orden de la tabla de entrada.

---

## Referencias

- Arpaci-Dusseau, R. H., & Arpaci-Dusseau, A. C. (2018). *Operating systems: Three easy pieces*. Arpaci-Dusseau Books.
- Silberschatz, A., Galvin, P. B., & Gagne, G. (2018). *Operating system concepts* (10.ª ed.). Wiley.
- Stallings, W. (2018). *Operating systems: Internals and design principles* (9.ª ed.). Pearson.
- Tanenbaum, A. S., & Bos, H. (2015). *Modern operating systems* (4.ª ed.). Pearson.
