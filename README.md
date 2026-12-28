# AdventOfCode_PCM — Advent of Code 2026 

Entrega grupal de **5 problemas de Advent of Code 2026** implementados en C++, cubriendo las 5 técnicas/estructuras del curso y respetando las restricciones de bibliotecas de la asignatura.

**Integrantes del grupo:** [Marcos Barea Lozano], [César Ribón Martínez], [Pablo Sánchez Tilve]

---

## Días incluidos y técnicas 

| **Día 1: Dusty Shed**| **Tablas hash**  | `Primer_dia/` |

| **Día 5: Rhythmic Factory** | **Grafos** + **Tablas hash** | `dia_5/` |

| **Día 8: Word Pass** | **Divide y vencerás** | `day_8/` |

| **Día 11: Sprawling Warehouse** | **Árboles** + **Divide y vencerás** | `dia_11/` |

| **Día 12: Unfathomable Workshop** | **Programación dinámica (memoria dinámica)** | `day_12/` |

### Motivación de la elección por problema

- **Día 1 — Dusty Shed:** Elegido para representar **Tablas hash** reutilizando directamente `HashTable.h` de las prácticas de laboratorio. En vez de resolverlo ordenando frecuencias con fuerza bruta, adaptamos la tabla con hash polinómico (base 131), capacidad prima (`10007`), método `increment()` y obtención simultánea de los 3 IDs más y menos frecuentes en una sola pasada (`obtenerTop3YMin3`).
  
- **Día 5 — Rhythmic Factory:** Elegido para **Grafos** porque permite modelar de forma muy limpia un **grafo dirigido implícito** donde cada valor en pantalla es un vértice y cada botón es una arista. Se resuelve con **BFS** mediante una cola FIFO construida sobre `std::vector` y un índice de lectura. Además, combina dos estructuras según el dominio: `HashTable<int>` (de prácticas, agrupada en `dia5.h`) en la Parte 1 —donde no hay límite de dígitos y se poda al superar 3 pulsaciones.
  
- **Día 8 — Word Pass:** Elegido para **Divide y vencerás** porque la Parte 2 añade un desplazamiento al índice inicial, haciendo imposible construir la cadena en memoria. Nos resultó especialmente interesante plantear una reducción inversa recursiva que retrocede desde la posición objetivo hasta la semilla evitando errores de redondeo (`sqrt`) y desbordamientos numéricos en `long long`.
  
- **Día 11 — Sprawling Warehouse:** Elegido para **Árboles** (y **Divide y vencerás**) porque exige invertir el programa de arriba abajo propagando intervalos cerrados `[l, r]` en lugar de probar enteros por fuerza bruta. Además nos permitió adaptar `BSTree.h` de prácticas (`insertUnique` e `inorder`) para ordenar y fusionar los intervalos en cada nivel, junto con inserción balanceada desde la mitad (`expandirBalanceado`) y suma recursiva por divide y vencerás (`sumarIntervalos`).
  
- **Día 12 — Unfathomable Workshop:** Elegido para **Programación dinámica (memoria dinámica)** frente a otras opciones más directas porque tras 8 expansiones recursivas el mapa completo resulta gigantesco y no cabe en memoria. Aprovechando que cada habitación en modo *mundane* tiene exactamente una puerta en cada uno de sus 4 muros exteriores (N, E, S, W), calculamos primero el nivel base y aplicamos programación dinámica por niveles (`expandirNivel`) para obtener el camino mínimo exacto en tiempo asumible.

---

## Estructura, compilación y ejecución

## Estructura, compilación y ejecución

Cada día está en su propia carpeta con su `.cpp`, todas sus cabeceras `.h` (incluidas mediante rutas relativas) y su fichero de entrada. Para compilar y ejecutar hay que situarse primero dentro de la carpeta correspondiente:

```bash
cd <carpeta_del_dia>
g++ -std=c++11 <archivo.cpp> -o <ejecutable>
./<ejecutable>

## IA

Se ha empleado como única herramienta de IA la suscripción de gemini para estudiantes que ofrece la universidad.El uso detallado de herramientas IA en los códigos está puesto en comentarios en cada código de cada día por separado.
