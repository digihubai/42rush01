#include "rush01.h"  // Incluye las definiciones de funciones de rush01.h

/*
** ============================================================================
** ARCHIVO: main.c
** PROPÓSITO: Maneja entrada, validación y verificación de restricciones
** ============================================================================
** 
** FUNCIONES EN ESTE ARCHIVO:
** 1. parse_input()     - Convierte string a números
** 2. is_valid()        - Valida colocación de número (reglas Sudoku)
** 3. count_visible()   - Cuenta cajas visibles desde una dirección
** 4. check_all()       - Verifica las 16 restricciones de visibilidad
** 5. main()            - Punto de entrada, orquesta todo
** 
** CONEXIÓN CON OTROS ARCHIVOS:
** - Llama a solve() de utils.c
** - Llama a print_grid() de utils.c
** - Es llamado por: ninguno (es el punto de entrada)
** 
** Visual del flujo:
**   Usuario ejecuta → main() → parse_input() → inicializar grid → 
**   → solve() (utils.c) → ¿solución? → print_grid() (utils.c) / Error
*/

/*
** ============================================================================
** FUNCIÓN 1: parse_input()
** ============================================================================
** PROPÓSITO: Parsea el string de entrada y valida el formato
** 
** FORMATO ESPERADO: "N N N N N N N N N N N N N N N N"
**                    ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑
**                    16 números (1-4) separados por espacios
**                    Total: 31 caracteres (16 números + 15 espacios)
** 
** ORDEN DE LOS 16 NÚMEROS:
**   Posiciones 0-3:   columnas desde arriba
**   Posiciones 4-7:   columnas desde abajo
**   Posiciones 8-11:  filas desde izquierda
**   Posiciones 12-15: filas desde derecha
** 
** Visual del significado:
**        0   1   2   3
**      ┌───┬───┬───┬───┐
**    8 │   │   │   │   │ 12
**      ├───┼───┼───┼───┤
**    9 │   │   │   │   │ 13
**      ├───┼───┼───┼───┤
**   10 │   │   │   │   │ 14
**      ├───┼───┼───┼───┤
**   11 │   │   │   │   │ 15
**      └───┴───┴───┴───┘
**        4   5   6   7
*/
int	parse_input(char *str, int constraints[16])
{
	int	i;    // Índice para recorrer el string
	int	idx;  // Índice para el array de constraints (0-15)

	i = 0;    // Empezamos desde el primer carácter
	idx = 0;  // Empezamos desde la primera constraint
	while (str[i] && idx < 16)  // Mientras no llegamos al final Y no tenemos 16 números
	{
		if (i % 2 == 0)  // Posiciones pares (0, 2, 4...) deben ser números
		{
			// Validar que es un número entre '1' y '4'
			if (str[i] < '1' || str[i] > '4')
				return (0);  // Error: número inválido
			// Convertir de carácter a número y guardar
			// Ejemplo: '3' - '0' = 51 - 48 = 3
			constraints[idx++] = str[i] - '0';
		}
		else if (str[i] != ' ')  // Posiciones impares deben ser espacios
			return (0);  // Error: no hay espacio donde debería
		i++;  // Avanzar al siguiente carácter
	}
	// Verificar que tenemos exactamente 16 números y llegamos al final del string
	if (idx != 16 || str[i] != '\0')
		return (0);  // Error: formato incorrecto
	return (1);  // Todo correcto
}

/*
** ============================================================================
** FUNCIÓN 2: is_valid()
** ============================================================================
** PROPÓSITO: Verifica si podemos colocar un número en una posición
**            siguiendo reglas tipo Sudoku (no repetir en fila ni columna)
** 
** EJEMPLO:
**   Grid actual:
**     1 2 3 ?
**     2 ? ? ?
**     3 ? ? ?
**     ? ? ? ?
** 
**   ¿Puedo colocar 1 en fila 0, columna 3? NO (ya hay 1 en esa fila)
**   ¿Puedo colocar 4 en fila 0, columna 3? SÍ (no hay 4 en fila ni columna)
**   ¿Puedo colocar 2 en fila 1, columna 1? NO (ya hay 2 en esa fila)
*/
int	is_valid(int grid[4][4], int row, int col, int num)
{
	int	i;  // Índice para recorrer fila y columna

	i = 0;  // Empezamos desde la primera posición
	while (i < 4)  // Recorremos las 4 posiciones
	{
		// Verificamos dos cosas al mismo tiempo:
		// 1. grid[row][i] == num → ¿El número ya está en esta fila?
		// 2. grid[i][col] == num → ¿El número ya está en esta columna?
		if (grid[row][i] == num || grid[i][col] == num)
			return (0);  // Ya existe, no es válido colocar
		i++;  // Siguiente posición
	}
	return (1);  // No encontramos el número, es válido colocar
}

/*
** ============================================================================
** FUNCIÓN 3: count_visible()
** ============================================================================
** PROPÓSITO: Cuenta cuántas cajas son visibles desde un lado
** 
** REGLA: Una caja es visible si ninguna caja más alta la bloquea
** 
** EJEMPLO VISUAL:
**   Array: [1, 3, 2, 4]
** 
**   Desde la IZQUIERDA (reverse = 0):
**     1 → visible (altura max = 1, contador = 1)
**       ┌─┐
**       │1│
**       └─┘
**     3 → visible (altura 3 > 1, max = 3, contador = 2)
**       ┌─┐┌───┐
**       │1││ 3 │
**       └─┘└───┘
**     2 → NO visible (altura 2 < 3, bloqueada)
**       ┌─┐┌───┐┌──┐
**       │1││ 3 ││2 │
**       └─┘└───┘└──┘
**     4 → visible (altura 4 > 3, max = 4, contador = 3)
**       ┌─┐┌───┐┌──┐┌────┐
**       │1││ 3 ││2 ││ 4  │
**       └─┘└───┘└──┘└────┘
**   Total visible: 3
** 
**   Desde la DERECHA (reverse = 1):
**     4 → visible (altura max = 4, contador = 1)
**     2 → NO visible (2 < 4)
**     3 → NO visible (3 < 4)
**     1 → NO visible (1 < 4)
**   Total visible: 1
*/
int	count_visible(int arr[4], int reverse)
{
	int	visible;    // Contador de cajas visibles
	int	max;        // Altura máxima vista hasta ahora
	int	i;          // Índice para recorrer el array

	visible = 0;  // Empezamos con 0 cajas visibles
	max = 0;      // No hemos visto ninguna caja aún
	i = 0;        // Empezamos desde el principio
	while (i < 4)  // Recorremos las 4 posiciones
	{
		if (reverse)  // Si vamos en reversa (de derecha a izquierda o abajo a arriba)
		{
			// Accedemos al array al revés: posición 3, 2, 1, 0
			if (arr[3 - i] > max)  // ¿Esta caja es más alta que la máxima vista?
			{
				visible++;         // Sí, es visible
				max = arr[3 - i];  // Actualizamos la altura máxima
			}
		}
		else  // Si vamos normal (de izquierda a derecha o arriba a abajo)
		{
			// Accedemos al array normal: posición 0, 1, 2, 3
			if (arr[i] > max)  // ¿Esta caja es más alta que la máxima vista?
			{
				visible++;     // Sí, es visible
				max = arr[i];  // Actualizamos la altura máxima
			}
		}
		i++;  // Siguiente posición
	}
	return (visible);  // Devolvemos cuántas cajas son visibles
}

/*
** ============================================================================
** FUNCIÓN 4: check_all()
** ============================================================================
** PROPÓSITO: Verifica que la cuadrícula completa cumpla las 16 restricciones
** 
** RESTRICCIONES (c = constraints):
**   c[0-3]:   Columnas vistas desde ARRIBA
**   c[4-7]:   Columnas vistas desde ABAJO
**   c[8-11]:  Filas vistas desde IZQUIERDA
**   c[12-15]: Filas vistas desde DERECHA
** 
** Visual del proceso:
**        ↓ c[0-3]
**      ┌───┬───┬───┬───┐
** c[8] │ 1 │ 2 │ 3 │ 4 │ c[12] → verificar fila 0
**      ├───┼───┼───┼───┤
** c[9] │ 2 │ 3 │ 4 │ 1 │ c[13] → verificar fila 1
**      ├───┼───┼───┼───┤
**c[10] │ 3 │ 4 │ 1 │ 2 │ c[14] → verificar fila 2
**      ├───┼───┼───┼───┤
**c[11] │ 4 │ 1 │ 2 │ 3 │ c[15] → verificar fila 3
**      └───┴───┴───┴───┘
**        ↑ c[4-7]
**        verificar columnas 0-3
*/
int	check_all(int grid[4][4], int c[16])
{
	int	i;       // Índice para filas/columnas
	int	arr[4];  // Array temporal para extraer fila o columna
	int	j;       // Índice para copiar valores

	i = 0;  // Empezamos con la primera fila/columna
	while (i < 4)  // Procesamos las 4 filas y 4 columnas
	{
		// ===== VERIFICAR FILA i =====
		j = 0;  // Empezamos desde la primera columna
		while (j < 4)  // Copiamos las 4 columnas de la fila i
		{
			arr[j] = grid[i][j];  // arr ahora tiene [grid[i][0], grid[i][1], grid[i][2], grid[i][3]]
			j++;
		}
		// Verificar visibilidad desde IZQUIERDA (reverse=0) contra c[8+i]
		// Y visibilidad desde DERECHA (reverse=1) contra c[12+i]
		if (count_visible(arr, 0) != c[8 + i] || count_visible(arr, 1) != c[12 + i])
			return (0);  // La fila no cumple las restricciones
		
		// ===== VERIFICAR COLUMNA i =====
		j = 0;  // Empezamos desde la primera fila
		while (j < 4)  // Copiamos las 4 filas de la columna i
		{
			arr[j] = grid[j][i];  // arr ahora tiene [grid[0][i], grid[1][i], grid[2][i], grid[3][i]]
			j++;
		}
		// Verificar visibilidad desde ARRIBA (reverse=0) contra c[i]
		// Y visibilidad desde ABAJO (reverse=1) contra c[4+i]
		if (count_visible(arr, 0) != c[i] || count_visible(arr, 1) != c[4 + i])
			return (0);  // La columna no cumple las restricciones
		
		i++;  // Siguiente fila/columna
	}
	return (1);  // Todas las restricciones se cumplen
}

/*
** ============================================================================
** FUNCIÓN 5: main()
** ============================================================================
** PROPÓSITO: Punto de entrada del programa, orquesta todo el flujo
** 
** FLUJO COMPLETO:
** 1. Validar argumentos (debe haber exactamente 1 argumento)
** 2. Parsear el string de entrada → array de 16 constraints
** 3. Inicializar la cuadrícula a 0 (vacía)
** 4. Llamar al solver (en utils.c)
** 5. Si hay solución → imprimir; si no → "Error"
** 
** Visual del flujo:
**   ./rush-01 "4 3 2 1..." → argc=2, argv[1]="4 3 2 1..."
**        ↓
**   parse_input() → ¿formato válido?
**        ↓ sí               ↓ no
**   inicializar grid     Error
**        ↓
**   solve() → backtracking recursivo
**        ↓ solución         ↓ sin solución
**   print_grid()         Error
*/
int	main(int argc, char **argv)
{
	int	grid[4][4];        // Cuadrícula 4x4 donde colocamos números
	int	constraints[16];   // Array con las 16 restricciones de visibilidad
	int	i;                 // Índice para filas
	int	j;                 // Índice para columnas

	// ===== PASO 1: Validar argumentos =====
	// Debe haber exactamente 2 argumentos: nombre programa + string de entrada
	// Ejemplo: ./rush-01 "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
	//          argv[0]    argv[1]
	if (argc != 2 || !parse_input(argv[1], constraints))
	{
		write(1, "Error\n", 6);  // Imprimir "Error\n" (6 caracteres)
		return (1);  // Salir con código de error
	}
	
	// ===== PASO 2: Inicializar cuadrícula a 0 (vacía) =====
	i = 0;  // Empezamos con la fila 0
	while (i < 4)  // Recorremos las 4 filas
	{
		j = 0;  // Empezamos con la columna 0
		while (j < 4)  // Recorremos las 4 columnas
			grid[i][j++] = 0;  // Colocamos 0 (vacío) y avanzamos columna
		i++;  // Siguiente fila
	}
	
	// ===== PASO 3: Intentar resolver =====
	// solve() está definido en utils.c
	// Usa backtracking recursivo para llenar la cuadrícula
	if (solve(grid, constraints, 0))  // Si encuentra solución (devuelve 1)
		print_grid(grid);  // Imprimir la solución (función en utils.c)
	else  // Si no hay solución (devuelve 0)
		write(1, "Error\n", 6);  // Imprimir "Error\n"
	
	return (0);  // Salir exitosamente
}
