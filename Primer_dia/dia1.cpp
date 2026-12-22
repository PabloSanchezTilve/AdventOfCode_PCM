/*
 * Dia 1 - IDs del tren (Advent of Code 2026)
 * Categoria: Tablas hash (HashTable.h de practicas PRA)
 * Hemos hecho uso de las funciones ya creadas en prácticas y hemos añadido las que hemos creido necesarias.
 *
 * Uso de IA:
 * -resolución de errores y problemas al compilar: (desbordmientos y runtime errors)
 * - Parte apoyada: adaptacion de HashTable.h (hash polinomico base 131),revision de estilo y eficiencia segun la rubrica.
 * - Prompts utilizados:
 *     1) "Por que me da error? como evito los desbordamientos?"
 *     2) "Como cambio una variable de un tipo a otro?."
 *     3) "Según la rúbrica que te he enviado, tengo bien el código? hay algun requisito que me falte?.
 * * - Verificacion y adaptacion: partiendo del HashTable.h de practicas, se dejaron
 *   los #include como rutas relativas en la misma carpeta y solo se usaron las bibliotecas que conocíamos. 
 *   Compilado y probado con input.txt:
 *     Parte 1 -> 890 (7), 768 (6), 267 (6) = 182499840
 *     Parte 2 -> 657 (1), 224 (1), 938 (2) = 138043584
 */

#include <iostream>
#include <fstream>
#include <string>
#include "HashTable.h"

using namespace std;

// Clase que agrupa el conteo de IDs y la busqueda de los 3 mas y menos repetidos
class AnalizadorIDs {
    private:
        HashTable<int> frecuencias; // guarda cada ID y cuantas veces sale

        // Arrays para el top 3 de maximos y minimos (claves y repeticiones)
        string maxKeys[3];
        int maxVals[3];
        string minKeys[3];
        int minVals[3];

        // Cuantos huecos de cada array se han rellenado (por si hubiera menos de 3 IDs)
        int nMax;
        int nMin;

        // Muestra los 3 IDs con su frecuencia y calcula el producto
        void mostrarResultado(const string& etiqueta,
                              const string keys[3],
                              const int vals[3]) const {
            // long long para que no se desborde al multiplicar 3 IDs grandes
            long long producto = 1;
            cout << etiqueta << ": ";
            for (int i = 0; i < 3; i++) {
                // La clave se guarda como string, asi que la pasamos a numero
                long long id = stoll(keys[i]);
                producto *= id;
                cout << id << " (" << vals[i] << ")";
                if (i < 2) {
                    cout << ", ";
                }
            }
            cout << endl;
            cout << "Resultado " << etiqueta << ": " << producto << endl;
        }

    public:
        // Capacidad prima (10007) por defecto para repartir mejor las claves
        AnalizadorIDs(int capacidad = 10007)
            : frecuencias(capacidad), maxVals{0, 0, 0}, minVals{0, 0, 0}, nMax(0), nMin(0) {}

        // Lee todos los IDs del fichero y va sumando sus apariciones en la tabla
        bool cargarDatos(const string& rutaArchivo) {
            ifstream archivo(rutaArchivo);
            if (!archivo.is_open()) {
                cerr << "Error: no se pudo abrir " << rutaArchivo << endl;
                return false;
            }

            long long id;
            while (archivo >> id) {
                // Al leerlo primero como numero quitamos espacios, \r o ceros delante
                frecuencias.increment(to_string(id), 1);
            }
            archivo.close();
            return true;
        }

        // Saca maximos y minimos de una sola vez y comprueba que haya al menos 3 IDs
        bool calcularExtremos() {
            frecuencias.obtenerTop3YMin3(maxKeys, maxVals, nMax, minKeys, minVals, nMin);
            if (nMax < 3 || nMin < 3) {
                cerr << "Error: se necesitan al menos 3 IDs distintos." << endl;
                return false;
            }
            return true;
        }

        // Reutilizan la misma funcion para imprimir cada parte
        void resolverParte1() const {
            mostrarResultado("Parte 1 (3 mas frecuentes)", maxKeys, maxVals);
        }

        void resolverParte2() const {
            mostrarResultado("Parte 2 (3 menos frecuentes)", minKeys, minVals);
        }
};

int main() {
    AnalizadorIDs analizador;

    if (!analizador.cargarDatos("input.txt")) {
        return 1;
    }
    if (!analizador.calcularExtremos()) {
        return 1;
    }

    analizador.resolverParte1();
    analizador.resolverParte2();

    return 0;
}