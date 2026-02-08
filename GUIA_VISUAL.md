# 🎯 GUÍA VISUAL COMPLETA - RUSH-01

## 📂 ESTRUCTURA DEL PROYECTO

```
rush-01/
├── rush01.h     ← Define todas las funciones (como un índice)
├── main.c       ← Validación, parseo, verificación
├── utils.c      ← Algoritmo de resolución (backtracking)
└── Makefile     ← Comandos de compilación
```

---

## 🔄 CONEXIÓN ENTRE ARCHIVOS

```
┌─────────────────────────────────────────────────────────────┐
│                         RUSH01.H                            │
│  (Define qué funciones existen y dónde buscarlas)          │
│                                                             │
│  • solve() → está en utils.c                                │
│  • is_valid() → está en main.c                              │
│  • check_all() → está en main.c                             │
│  • print_grid() → está en utils.c                           │
│  • parse_input() → está en main.c                           │
└─────────────────────────────────────────────────────────────┘
           ↓                                    ↓
┌──────────────────────────┐      ┌──────────────────────────┐
│        MAIN.C            │      │        UTILS.C           │
│                          │      │                          │
│ ✓ main()                 │      │ ✓ solve()                │
│ ✓ parse_input()          │◄────►│ ✓ print_grid()           │
│ ✓ is_valid()             │      │                          │
│ ✓ count_visible()        │      │  (Llama a is_valid()     │
│ ✓ check_all()            │      │   y check_all())         │
└──────────────────────────┘      └──────────────────────────┘
```

---

## 🚀 FLUJO COMPLETO DEL PROGRAMA

```
USUARIO EJECUTA:
./rush-01 "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 1: main() - Validar argumentos          │
│  ¿argc == 2? ✓                                │
└───────────────────────────────────────────────┘
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 2: parse_input() - Parsear entrada      │
│                                                │
│  String: "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"    │
│          ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓    │
│  Array: [4,3,2,1,1,2,2,2,4,3,2,1,1,2,2,2]     │
└───────────────────────────────────────────────┘
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 3: Inicializar grid a 0                 │
│                                                │
│     0 0 0 0                                    │
│     0 0 0 0                                    │
│     0 0 0 0                                    │
│     0 0 0 0                                    │
└───────────────────────────────────────────────┘
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 4: solve() - BACKTRACKING RECURSIVO     │
│                                                │
│  Posición 0: prueba 1,2,3,4                   │
│    ↓ 1 es válido                               │
│  Posición 1: prueba 1,2,3,4                   │
│    ↓ 2 es válido (1 ya está en fila)          │
│  Posición 2: prueba 1,2,3,4                   │
│    ↓ 3 es válido                               │
│  ...continúa hasta pos=16...                  │
│                                                │
│  Cuando pos=16 → check_all()                  │
└───────────────────────────────────────────────┘
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 5: check_all() - Verificar restricciones│
│                                                │
│  ✓ Columna 0 desde arriba: 4 cajas visibles   │
│  ✓ Columna 1 desde arriba: 3 cajas visibles   │
│  ...verifica las 16 restricciones...          │
│  ✓ Todas las restricciones OK                 │
└───────────────────────────────────────────────┘
                    ↓
┌───────────────────────────────────────────────┐
│  PASO 6: print_grid() - Imprimir solución     │
│                                                │
│  1 2 3 4                                       │
│  2 3 4 1                                       │
│  3 4 1 2                                       │
│  4 1 2 3                                       │
└───────────────────────────────────────────────┘
                    ↓
              PROGRAMA TERMINA
```

---

## 📊 INTERPRETACIÓN DE LAS 16 RESTRICCIONES

```
Entrada: "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"
         ↓
Array:   [4,3,2,1,1,2,2,2,4,3,2,1,1,2,2,2]
         
Índices: [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15]

Significado visual:

        [0] [1] [2] [3]  ← Columnas vistas desde ARRIBA
         4   3   2   1
         ↓   ↓   ↓   ↓
       ┌───┬───┬───┬───┐
  [8]→ │   │   │   │   │ ←[12]
   4   │   │   │   │   │  1
       ├───┼───┼───┼───┤
  [9]→ │   │   │   │   │ ←[13]
   3   │   │   │   │   │  2
       ├───┼───┼───┼───┤
 [10]→ │   │   │   │   │ ←[14]
   2   │   │   │   │   │  2
       ├───┼───┼───┼───┤
 [11]→ │   │   │   │   │ ←[15]
   1   │   │   │   │   │  2
       └───┴───┴───┴───┘
         ↑   ↑   ↑   ↑
         1   2   2   2
        [4] [5] [6] [7]  ← Columnas vistas desde ABAJO

Filas:
  [8-11]:  Vistas desde IZQUIERDA  → [4,3,2,1]
  [12-15]: Vistas desde DERECHA    → [1,2,2,2]

Columnas:
  [0-3]:   Vistas desde ARRIBA     → [4,3,2,1]
  [4-7]:   Vistas desde ABAJO      → [1,2,2,2]
```

---

## 🔢 CÓMO FUNCIONA count_visible()

### Ejemplo: Array [1, 3, 2, 4]

#### Desde la IZQUIERDA (reverse = 0):

```
Paso 1: Ver 1
   max = 0 → 1 > 0 ✓ → visible = 1, max = 1
   
   ┌─┐
   │1│
   └─┘

Paso 2: Ver 3
   max = 1 → 3 > 1 ✓ → visible = 2, max = 3
   
   ┌─┐┌───┐
   │1││ 3 │
   └─┘└───┘

Paso 3: Ver 2
   max = 3 → 2 > 3 ✗ → visible = 2 (sin cambios)
   
   ┌─┐┌───┐┌──┐
   │1││ 3 ││2 │ ← bloqueada por el 3
   └─┘└───┘└──┘

Paso 4: Ver 4
   max = 3 → 4 > 3 ✓ → visible = 3, max = 4
   
   ┌─┐┌───┐┌──┐┌────┐
   │1││ 3 ││2 ││ 4  │
   └─┘└───┘└──┘└────┘

RESULTADO: 3 cajas visibles desde la izquierda
```

#### Desde la DERECHA (reverse = 1):

```
Paso 1: Ver 4 (arr[3])
   max = 0 → 4 > 0 ✓ → visible = 1, max = 4
   
   ┌────┐
   │ 4  │
   └────┘

Paso 2: Ver 2 (arr[2])
   max = 4 → 2 > 4 ✗ → visible = 1 (sin cambios)
   
   ┌──┐┌────┐
   │2 ││ 4  │ ← bloqueada
   └──┘└────┘

Paso 3: Ver 3 (arr[1])
   max = 4 → 3 > 4 ✗ → visible = 1 (sin cambios)
   
   ┌───┐┌──┐┌────┐
   │ 3 ││2 ││ 4  │ ← bloqueada
   └───┘└──┘└────┘

Paso 4: Ver 1 (arr[0])
   max = 4 → 1 > 4 ✗ → visible = 1 (sin cambios)
   
   ┌─┐┌───┐┌──┐┌────┐
   │1││ 3 ││2 ││ 4  │ ← bloqueada
   └─┘└───┘└──┘└────┘

RESULTADO: 1 caja visible desde la derecha (solo el 4)
```

---

## 🔄 ALGORITMO BACKTRACKING EXPLICADO

```
CONCEPTO:
- Intenta todas las posibilidades
- Si se queda atascado, retrocede y prueba otra opción
- Como resolver un laberinto: si llegas a un callejón sin salida,
  vuelves atrás y pruebas otro camino

ÁRBOL DE DECISIONES (simplificado):

                    POSICIÓN 0
                   /  |  |  \
                  1   2  3   4
                 /     \
            POS 1      POS 1
           / | \       / | \
          2  3  4     1  3  4
         /
    POS 2
    / | \
   1  3  4  (no puede 2, ya en fila)
  /
POS 3
  |
  4 (único que falta en fila)
  |
POS 4
...continúa...
  |
POS 16 → ¡GRID COMPLETA!
  |
check_all() → ¿todas las restricciones OK?
  |
  ├─ SÍ → ¡SOLUCIÓN ENCONTRADA! (devuelve 1)
  |
  └─ NO → BACKTRACK (devuelve 0, vuelve atrás)


EJEMPLO DE BACKTRACKING:

Intento 1:
  Grid:  1 2 3 4
         2 3 4 1
         3 4 1 2
         4 1 2 3
  
  check_all() → ¿OK?
  → Verifica restricción columna 0 desde arriba
  → count_visible([1,2,3,4], 0) = 4
  → Constraint dice 4 ✓
  → ...verifica todas...
  → ¡TODAS OK! → SOLUCIÓN ✓

Intento (hipotético) que falla:
  Grid:  1 2 3 4
         2 1 4 3  ← violación: restricción fila 1
         ...
  
  solve(pos=8) → prueba números
  → Todos los números 1-4 llevan a fallos
  → Devuelve 0 (fallo)
  → Backtrack a pos=7
  → grid[1][3] = 0 (borra el 3)
  → Prueba siguiente número
```

---

## 🧮 CONVERSIÓN POSICIÓN → FILA/COLUMNA

```
pos = 0 a 15 (16 posiciones totales)

Fórmula:
  fila = pos / 4  (división entera)
  columna = pos % 4  (resto)

Tabla de conversión:

pos │ fila │ col │ Posición en grid
────┼──────┼─────┼──────────────────
  0 │  0   │  0  │ ┌─→ Aquí
    │      │     │ │
    │      │     │ │
    │      │     │ │
────┼──────┼─────┼──────────────────
  1 │  0   │  1  │   ┌─→ Aquí
    │      │     │
    │      │     │
    │      │     │
────┼──────┼─────┼──────────────────
  5 │  1   │  1  │
    │      │     │   ┌─→ Aquí
    │      │     │
    │      │     │
────┼──────┼─────┼──────────────────
 15 │  3   │  3  │
    │      │     │
    │      │     │
    │      │     │         ┌─→ Aquí

Visual completo:

  col:  0   1   2   3
     ┌───┬───┬───┬───┐
  0  │ 0 │ 1 │ 2 │ 3 │  ← fila 0
     ├───┼───┼───┼───┤
  1  │ 4 │ 5 │ 6 │ 7 │  ← fila 1
     ├───┼───┼───┼───┤
  2  │ 8 │ 9 │10 │11 │  ← fila 2
     ├───┼───┼───┼───┤
  3  │12 │13 │14 │15 │  ← fila 3
     └───┴───┴───┴───┘
```

---

## 🎓 CONCEPTOS CLAVE

### 1. RECURSIÓN
```
Una función que se llama a sí misma

solve(pos=0) llama a solve(pos=1)
  solve(pos=1) llama a solve(pos=2)
    solve(pos=2) llama a solve(pos=3)
      ...
        solve(pos=15) llama a solve(pos=16)
          solve(pos=16) → caso base, devuelve resultado
        ← devuelve a pos=15
      ← devuelve a pos=3
    ← devuelve a pos=2
  ← devuelve a pos=1
← devuelve a pos=0
```

### 2. CASO BASE
```
La condición que detiene la recursión

En solve():
  if (pos == 16)  ← CASO BASE
    return (check_all(...))

Sin caso base → recursión infinita → programa se cuelga
```

### 3. BACKTRACKING
```
"Probar y deshacer"

grid[row][col] = num;  ← Probar
if (solve(...))        ← ¿Funciona?
  return (1);          ← Sí, terminar
grid[row][col] = 0;    ← No, deshacer
```

---

## 🐛 MANEJO DE ERRORES

```
Error 1: Número de argumentos incorrecto
  ./rush-01            ← Error (falta argumento)
  ./rush-01 "..." "..." ← Error (demasiados argumentos)

Error 2: Formato inválido
  ./rush-01 "1234..."  ← Error (faltan espacios)
  ./rush-01 "1 2 3 5..." ← Error (5 no es válido)
  ./rush-01 "1 2 3"    ← Error (faltan números)

Error 3: Sin solución
  ./rush-01 "1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1"
  ↓
  solve() no encuentra configuración válida
  ↓
  Devuelve 0
  ↓
  main() imprime "Error"
```

---

## ✅ COMPILACIÓN Y EJECUCIÓN

```bash
# Compilar
make

# Ejecutar con ejemplo válido
./rush-01 "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2"

# Salida esperada:
# 1 2 3 4
# 2 3 4 1
# 3 4 1 2
# 4 1 2 3

# Limpiar archivos objeto
make clean

# Limpiar todo
make fclean

# Recompilar desde cero
make re
```

---

## 📚 RESUMEN DE FUNCIONES

| Función | Archivo | Propósito |
|---------|---------|-----------|
| `main()` | main.c | Punto de entrada, orquesta todo |
| `parse_input()` | main.c | Convierte string a array |
| `is_valid()` | main.c | Verifica reglas Sudoku |
| `count_visible()` | main.c | Cuenta cajas visibles |
| `check_all()` | main.c | Verifica 16 restricciones |
| `solve()` | utils.c | Backtracking recursivo |
| `print_grid()` | utils.c | Imprime solución |

---

¡Buena suerte en la evaluación! 🚀
