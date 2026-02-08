#include "rush01.h"  // Incluye las definiciones de funciones

/*
** ============================================================================
** ARCHIVO: utils.c
** PROPÓSITO: Contiene el algoritmo de resolución y la función de impresión
** ============================================================================
** 
** FUNCIONES EN ESTE ARCHIVO:
** 1. print_grid() - Imprime la solución final
** 2. solve()      - Algoritmo de backtracking recursivo
** 
** CONEXIÓN CON OTROS ARCHIVOS:
** - Es llamado por: main() en main.c
** - Llama a: is_valid() en main.c
** - Llama a: check_all() en main.c
** 
** Visual del flujo:
**   main.c llama → solve() → intenta número 1-4 en cada posición
**                    ↓
**              is_valid()? (main.c)
**                    ↓ sí
**              colocar número → solve() recursivo
**                    ↓
**              ¿grid completa? → check_all() (main.c)
**                    ↓ todas ok
**              print_grid() ← main() llama si solve() devuelve 1
*/

/*
** ============================================================================
** FUNCIÓN 1: print_grid()
** ============================================================================
** PROPÓSITO: Imprime la cuadrícula resuelta en formato requerido
** 
** FORMATO DE SALIDA:
**   N N N N\n
**   N N N N\n
**   N N N N\n
**   N N N N\n
** 
**   Donde N es un número 1-4
**   Espacios entre números
**   Salto de línea al final de cada fila
** 
** EJEMPLO:
**   Cuadrícula:
**     grid[0] = {1, 2, 3, 4}
**     grid[1] = {2, 3, 4, 1}
**     grid[2] = {3, 4, 1, 2}
**     grid[3] = {4, 1, 2, 3}
** 
**   Salida en pantalla:
**     1 2 3 4
**     2 3 4 1
**     3 4 1 2
**     4 1 2 3
*/
void	print_grid(int grid[4][4])
{
	int		i;  // Índice para filas
	int		j;  // Índice para columnas
	char	c;  // Carácter a imprimir (convertimos número a carácter)

	i = 0;  // Empezamos con la fila 0
	while (i < 4)  // Recorremos las 4 filas
	{
		j = 0;  // Empezamos con la columna 0
		while (j < 4)  // Recorremos las 4 columnas
		{
			// Convertir número a carácter
			// Ejemplo: 3 + '0' = 3 + 48 = 51 = '3' en ASCII
			c = grid[i][j] + '0';
			write(1, &c, 1);  // Escribir el número en pantalla
			if (j < 3)  // Si no es la última columna
				write(1, " ", 1);  // Escribir un espacio
			j++;  // Siguiente columna
		}
		write(1, "\n", 1);  // Salto de línea al final de la fila
		i++;  // Siguiente fila
	}
}

/*
** ============================================================================
** FUNCIÓN 2: solve()
** ============================================================================
** PROPÓSITO: Resuelve el puzzle usando BACKTRACKING recursivo
** 
** ¿QUÉ ES BACKTRACKING?
** Es un algoritmo que prueba todas las posibilidades:
** 1. Intenta colocar un número
** 2. Si es válido, avanza recursivamente
** 3. Si se queda atascado, retrocede (backtrack) y prueba otro número
** 
** EJEMPLO VISUAL DEL PROCESO:
** 
** Posición 0 (fila 0, col 0):
**   Intenta 1 → válido → llama solve(pos=1)
**     Posición 1: intenta 1 → inválido (ya en fila)
**     Posición 1: intenta 2 → válido → llama solve(pos=2)
**       ...continúa...
**       Posición 15: ¡grid completa! → check_all()
**         Si todas las restricciones ok → ¡SOLUCIÓN!
**         Si alguna falla → backtrack
**       ...
**     Posición 1: intenta 3 → ...
**   Intenta 2 → válido → llama solve(pos=1)
**     ...
** 
** ÁRBOL DE DECISIÓN (simplificado):
**                     pos=0
**                  /  |  |  \
**                1   2  3   4
**               /
**            pos=1
**          /  |  \
**         2   3   4  (no puede 1, ya en columna)
**        /
**     pos=2
**     ...
** 
** PARÁMETROS EXPLICADOS:
**   pos = posición actual a llenar (0-15)
**   
**   pos → fila y columna:
**     pos=0  → fila=0, col=0  (esquina superior izquierda)
**     pos=1  → fila=0, col=1
**     pos=4  → fila=1, col=0
**     pos=15 → fila=3, col=3  (esquina inferior derecha)
**   
**   Fórmula de conversión:
**     fila = pos / 4  (división entera)
**     col  = pos % 4  (resto de la división)
**   
**   Ejemplos:
**     pos=0  → row=0/4=0, col=0%4=0
**     pos=5  → row=5/4=1, col=5%4=1
**     pos=11 → row=11/4=2, col=11%4=3
**     pos=15 → row=15/4=3, col=15%4=3
*/
int	solve(int grid[4][4], int constraints[16], int pos)
{
	int	row;  // Fila actual (0-3)
	int	col;  // Columna actual (0-3)
	int	num;  // Número que intentamos colocar (1-4)

	// ===== CASO BASE: Grid completa =====
	if (pos == 16)  // Si ya llenamos las 16 posiciones (0-15)
		return (check_all(grid, constraints));  // Verificar todas las restricciones
	
	// ===== CALCULAR FILA Y COLUMNA =====
	row = pos / 4;  // Dividir entre 4 para obtener la fila
	// Ejemplo: pos=7 → row=7/4=1 (fila 1)
	col = pos % 4;  // Resto de dividir entre 4 para obtener la columna
	// Ejemplo: pos=7 → col=7%4=3 (columna 3)
	
	// ===== INTENTAR NÚMEROS 1-4 =====
	num = 1;  // Empezamos probando con el 1
	while (num <= 4)  // Probamos del 1 al 4
	{
		// Verificar si podemos colocar este número aquí
		// is_valid() está en main.c y verifica reglas tipo Sudoku
		if (is_valid(grid, row, col, num))
		{
			// ===== COLOCAR NÚMERO =====
			grid[row][col] = num;  // Poner el número en la cuadrícula
			
			// ===== RECURSIÓN: Intentar llenar siguiente posición =====
			if (solve(grid, constraints, pos + 1))  // Llamada recursiva
				return (1);  // ¡Encontramos solución! Propagar éxito hacia arriba
			
			// ===== BACKTRACK: Deshacer si no funcionó =====
			// Si llegamos aquí, es porque solve(pos+1) devolvió 0
			// Significa que con este número no hay solución
			grid[row][col] = 0;  // Quitar el número (backtrack)
			// Continuamos el bucle para probar el siguiente número
		}
		num++;  // Siguiente número a probar
	}
	
	// ===== NINGÚN NÚMERO FUNCIONÓ =====
	// Probamos 1, 2, 3, 4 y ninguno llevó a una solución
	return (0);  // Devolver fallo, hacer backtrack en nivel anterior
}

/*
** ============================================================================
** EJEMPLO COMPLETO DE EJECUCIÓN
** ============================================================================
** 
** Entrada: "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
** 
** 1. main() parsea → constraints = [4,3,2,1,1,2,2,2,4,3,2,1,1,2,2,2]
** 
** 2. main() inicializa grid a 0:
**      0 0 0 0
**      0 0 0 0
**      0 0 0 0
**      0 0 0 0
** 
** 3. main() llama solve(grid, constraints, 0)
** 
** 4. solve() proceso (simplificado):
**    pos=0 (row=0,col=0):
**      prueba 1 → is_valid()=1 → grid[0][0]=1
**        pos=1 (row=0,col=1):
**          prueba 1 → is_valid()=0 (ya hay 1 en fila)
**          prueba 2 → is_valid()=1 → grid[0][1]=2
**            pos=2 (row=0,col=2):
**              prueba 1 → is_valid()=0 (ya hay 1 en fila)
**              prueba 2 → is_valid()=0 (ya hay 2 en fila)
**              prueba 3 → is_valid()=1 → grid[0][2]=3
**                pos=3 (row=0,col=3):
**                  prueba 1 → is_valid()=0
**                  prueba 2 → is_valid()=0
**                  prueba 3 → is_valid()=0
**                  prueba 4 → is_valid()=1 → grid[0][3]=4
**                    pos=4 (row=1,col=0):
**                      ...continúa el proceso...
**                      
**    Eventualmente llega a pos=16:
**      check_all() → verifica las 16 restricciones
**      Si todas ok → devuelve 1
**      
** 5. solve() devuelve 1 a main()
** 
** 6. main() llama print_grid():
**      Salida:
**      1 2 3 4
**      2 3 4 1
**      3 4 1 2
**      4 1 2 3
** 
** 7. Programa termina exitosamente
*/
