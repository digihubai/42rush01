#ifndef RUSH01_H
# define RUSH01_H

# include <unistd.h>  // Para usar la función write() que imprime en pantalla

/*
** ============================================================================
** ESTRUCTURA DEL PROYECTO
** ============================================================================
** 
** Este proyecto tiene 3 archivos:
** 
** 1. rush01.h (ESTE ARCHIVO)
**    - Define los prototipos de todas las funciones
**    - Conecta main.c con utils.c
**    - Como un índice que dice qué funciones existen
** 
** 2. main.c
**    - Punto de entrada del programa (función main)
**    - Parsea (analiza) la entrada del usuario
**    - Valida que los números se puedan colocar
**    - Cuenta cajas visibles desde cada dirección
**    - Verifica todas las restricciones de visibilidad
** 
** 3. utils.c
**    - Contiene el algoritmo de resolución (backtracking)
**    - Imprime la solución final
** 
** FLUJO DE CONEXIÓN:
** main.c llama a → solve() que está en utils.c
** solve() llama a → is_valid() y check_all() que están en main.c
** 
** Visual:
**     main.c ←→ rush01.h ←→ utils.c
**        ↓                      ↓
**    parse, validate       solve, print
**        ↓                      ↓
**        └──────→ SOLUCIÓN ←────┘
*/

/*
** ============================================================================
** PROTOTIPOS DE FUNCIONES
** ============================================================================
*/

/*
** Función: solve()
** Ubicación: utils.c
** Propósito: Resuelve el puzzle usando backtracking recursivo
** Parámetros:
**   - grid[4][4]: La cuadrícula 4x4 donde colocamos números 1-4
**   - constraints[16]: Array con las 16 restricciones de visibilidad
**   - pos: Posición actual (0-15) que estamos intentando llenar
** Retorna: 1 si encuentra solución, 0 si no hay solución
** Llamada desde: main() en main.c
** Llama a: is_valid() y check_all() en main.c
*/
int		solve(int grid[4][4], int constraints[16], int pos);

/*
** Función: is_valid()
** Ubicación: main.c
** Propósito: Verifica si un número se puede colocar en una posición
**            (reglas tipo Sudoku: no repetir en fila/columna)
** Parámetros:
**   - grid[4][4]: La cuadrícula actual
**   - row: Fila donde queremos colocar el número (0-3)
**   - col: Columna donde queremos colocar el número (0-3)
**   - num: El número que queremos colocar (1-4)
** Retorna: 1 si es válido colocar, 0 si ya existe en fila/columna
** Llamada desde: solve() en utils.c
*/
int		is_valid(int grid[4][4], int row, int col, int num);

/*
** Función: check_all()
** Ubicación: main.c
** Propósito: Verifica que la cuadrícula completa cumpla las 16 restricciones
**            de visibilidad (4 arriba, 4 abajo, 4 izquierda, 4 derecha)
** Parámetros:
**   - grid[4][4]: La cuadrícula completa
**   - constraints[16]: Las 16 restricciones en este orden:
**                      [0-3]: columnas desde arriba
**                      [4-7]: columnas desde abajo
**                      [8-11]: filas desde izquierda
**                      [12-15]: filas desde derecha
** Retorna: 1 si todas las restricciones se cumplen, 0 si alguna falla
** Llamada desde: solve() en utils.c cuando la cuadrícula está completa
** Llama a: count_visible() en main.c para contar cajas visibles
*/
int		check_all(int grid[4][4], int constraints[16]);

/*
** Función: print_grid()
** Ubicación: utils.c
** Propósito: Imprime la solución en formato requerido (números con espacios)
** Parámetros:
**   - grid[4][4]: La cuadrícula resuelta
** Retorna: nada (void)
** Llamada desde: main() en main.c cuando se encuentra solución
** Ejemplo de salida:
**   1 2 3 4
**   2 3 4 1
**   3 4 1 2
**   4 1 2 3
*/
void	print_grid(int grid[4][4]);

/*
** Función: parse_input()
** Ubicación: main.c
** Propósito: Convierte el string de entrada en array de números
**            Valida el formato (debe ser "N N N..." con 16 números del 1-4)
** Parámetros:
**   - str: El string de entrada del usuario
**   - constraints[16]: Array donde guardamos los 16 números parseados
** Retorna: 1 si el formato es válido, 0 si hay error
** Llamada desde: main() en main.c
** Ejemplo entrada: "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
*/
int		parse_input(char *str, int constraints[16]);

#endif
