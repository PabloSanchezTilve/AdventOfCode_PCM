/*
 * Dia 11 - Sprawling Warehouse (Advent of Code 2026)
 * Categorias: Arboles (BSTree.h de practicas) + Divide y venceras
 * Hemos hecho uso de las funciones ya creadas en prácticas y hemos añadido las que hemos creido necesarias.
 *
 * Uso de IA:
 * -resolución de errores y problemas al compilar:
 * - Parte apoyada:apoyo en algunas funciones del main,(expandir intervalo,aLongLong),revision de estilo y eficiencia segun la rubrica.
 * - Prompts utilizados:
 *     1) "crea una función que pase un texto a longlong"
 *     2) "Revisa mi codigo, hay peligro de desbordamientos?."
 *     3) "Según la rúbrica que te he enviado, tengo bien el código? hay algun requisito que me falte?.
 * * - Verificacion y adaptacion: partiendo del BSTree.h de practicas, se dejaron
 *   los #include como rutas relativas en la misma carpeta y solo se usaron las bibliotecas que conocíamos. 
 *   Compilado y probado con input.txt:
 *   Parte 1 (ubicacion para item 2026): 6106578
 *   Parte 2 (IDs de ubicacion que dan 2026): 135267916605056
 */

#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <vector>
#include "BSTree.h"

// Representa un rango cerrado [l, r] de valores posibles de acc.
// Se definen <, >, == y << para poder meter Intervalo directamente en BSTree.
class Intervalo {
    public:
        long long l; // extremo izquierdo (minimo)
        long long r; // extremo derecho (maximo)

        Intervalo(long long l = 0, long long r = 0) {
            this->l = l;
            this->r = r;
        }

        // Ordenamos primero por l, y si empatan por r
        bool operator<(const Intervalo &otro) const {
            if (l != otro.l) return l < otro.l;
            return r < otro.r;
        }

        bool operator>(const Intervalo &otro) const {
            if (l != otro.l) return l > otro.l;
            return r > otro.r;
        }

        bool operator==(const Intervalo &otro) const {
            return l == otro.l && r == otro.r;
        }

        friend std::ostream& operator<<(std::ostream &out, const Intervalo &iv) {
            out << "[" << iv.l << ", " << iv.r << "]";
            return out;
        }
};

// Guarda una linea del programa ya troceada
struct Instruccion {
    bool esSuma;      // true: acc = acc + X | false: acc = X - acc
    long long X;      // numero de la operacion
    bool tieneCond;   // true si lleva "if acc < Y" o "if acc > Y"
    bool esMenor;     // true: < Y | false: > Y
    long long Y;      // limite del if
};

// Clase que carga las instrucciones y resuelve las dos partes del dia 11
class Almacen {
    private:
        std::vector<Instruccion> programa;

        // Minimo y maximo propios para no usar <algorithm>
        static long long minimo(long long a, long long b) {
            return (a < b) ? a : b;
        }

        static long long maximo(long long a, long long b) {
            return (a > b) ? a : b;
        }

        // Parte la linea en palabras separando por espacios, tabs o \r (sin <sstream>)
        static std::vector<std::string> dividirPalabras(const std::string &texto) {
            std::vector<std::string> partes;
            std::string actual;
            for (int i = 0; i < (int)texto.size(); i++) {
                char c = texto[i];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                    if (!actual.empty()) {
                        partes.push_back(actual);
                        actual.clear();
                    }
                } else {
                    actual.push_back(c);
                }
            }
            if (!actual.empty()) {
                partes.push_back(actual);
            }
            return partes;
        }

        // Pasa un texto a long long (admite signo delante, ej. -359)
        static long long aLongLong(const std::string &s) {
            long long num = 0;
            long long signo = 1;
            int i = 0;
            if (!s.empty() && s[0] == '-') {
                signo = -1;
                i = 1;
            } else if (!s.empty() && s[0] == '+') {
                i = 1;
            }
            for (; i < (int)s.size(); i++) {
                if (s[i] >= '0' && s[i] <= '9') {
                    num = num * 10 + (s[i] - '0');
                }
            }
            return num * signo;
        }

        // Dice si el valor actual de acc cumple el if de la instruccion
        static bool cumpleCond(const Instruccion &inst, long long acc) {
            if (!inst.tieneCond) return true;
            if (inst.esMenor) return acc < inst.Y;
            return acc > inst.Y;
        }

        // Parte 1: ejecuta el programa de arriba abajo de forma recursiva
        long long simularRec(int idx, long long acc) const {
            if (idx >= (int)programa.size()) return acc; // ya no quedan instrucciones
            const Instruccion &inst = programa[idx];
            if (cumpleCond(inst, acc)) {
                if (inst.esSuma) acc = acc + inst.X;
                else acc = inst.X - acc;
            }
            return simularRec(idx + 1, acc);
        }

        // Deshace la operacion sobre un intervalo para saber de que valores venia
        static Intervalo invertirOperacion(const Instruccion &inst, const Intervalo &iv) {
            if (inst.esSuma) {
                // Si despues = antes + X, entonces antes = despues - X
                return Intervalo(iv.l - inst.X, iv.r - inst.X);
            }
            // Si despues = X - antes, entonces antes = X - despues
            // Al restar se da la vuelta al orden, por eso se cruzan r y l
            return Intervalo(inst.X - iv.r, inst.X - iv.l);
        }

        // Parte el intervalo segun si se cumplio el if o no, y mete las ramas validas al arbol
        static void expandirIntervalo(const Instruccion &inst, const Intervalo &iv,
                                      BSTree<Intervalo> &arbol) {
            // Si no hay if, solo existe un camino posible
            if (!inst.tieneCond) {
                arbol.insertUnique(invertirOperacion(inst, iv));
                return;
            }

            // Rama 1: si se cumplio el if -> deshacemos la operacion y recortamos al rango del if
            Intervalo ramaSi = invertirOperacion(inst, iv);
            if (inst.esMenor) {
                ramaSi.r = minimo(ramaSi.r, inst.Y - 1); // para cumplir acc < Y
            } else {
                ramaSi.l = maximo(ramaSi.l, inst.Y + 1); // para cumplir acc > Y
            }
            if (ramaSi.l <= ramaSi.r) { // si queda vacio (l > r) se descarta
                arbol.insertUnique(ramaSi);
            }

            // Rama 2: no se cumplio el if -> acc no cambio, solo recortamos a lo contrario del if
            Intervalo ramaNo = iv;
            if (inst.esMenor) {
                ramaNo.l = maximo(ramaNo.l, inst.Y); // no cumple < Y => >= Y
            } else {
                ramaNo.r = minimo(ramaNo.r, inst.Y); // no cumple > Y => <= Y
            }
            if (ramaNo.l <= ramaNo.r) {
                arbol.insertUnique(ramaNo);
            }
        }

        // Mete los intervalos al arbol empezando siempre por la mitad
        // (como ya vienen ordenados, asi evitamos que el arbol se tuerza como una lista)
        static void expandirBalanceado(const Instruccion &inst,
                                       const std::vector<Intervalo> &actuales,
                                       int izq, int der,
                                       BSTree<Intervalo> &arbol) {
            if (izq > der) return;
            int med = izq + (der - izq) / 2;
            expandirIntervalo(inst, actuales[med], arbol);
            expandirBalanceado(inst, actuales, izq, med - 1, arbol);
            expandirBalanceado(inst, actuales, med + 1, der, arbol);
        }

        // Junta intervalos que se solapan o van seguidos (ej. [1, 5] y [6, 9] -> [1, 9])
        // para que no se disparen las ramas al ir subiendo por el programa
        static std::vector<Intervalo> fusionar(const std::vector<Intervalo> &ordenados) {
            std::vector<Intervalo> res;
            if (ordenados.empty()) return res;

            Intervalo actual = ordenados[0];
            for (int i = 1; i < (int)ordenados.size(); i++) {
                if (ordenados[i].l <= actual.r + 1) {
                    if (ordenados[i].r > actual.r) {
                        actual.r = ordenados[i].r;
                    }
                } else {
                    res.push_back(actual);
                    actual = ordenados[i];
                }
            }
            res.push_back(actual);
            return res;
        }

        // Calcula los intervalos validos antes de ejecutar inst.
        // El arbol se crea aqui dentro para que se libere solo al salir de la funcion.
        static std::vector<Intervalo> avanzarNivelAtras(const Instruccion &inst,
                                                        const std::vector<Intervalo> &actuales) {
            BSTree<Intervalo> arbol;
            expandirBalanceado(inst, actuales, 0, (int)actuales.size() - 1, arbol);

            // Sacamos los intervalos ya ordenados desde el propio arbol y los fusionamos
            std::vector<Intervalo> ordenados;
            arbol.inorder(ordenados);
            return fusionar(ordenados);
        }

        // Recorre el programa hacia atras desde la ultima instruccion hasta la primera
        std::vector<Intervalo> resolverNivel(int idx,
                                             const std::vector<Intervalo> &actuales) const {
            if (idx < 0 || actuales.empty()) {
                return actuales;
            }
            std::vector<Intervalo> siguientes = avanzarNivelAtras(programa[idx], actuales);
            return resolverNivel(idx - 1, siguientes);
        }

        // Divide y venceras: suma cuantos numeros hay entre todos los intervalos disjuntos
        static long long sumarIntervalos(const std::vector<Intervalo> &v, int izq, int der) {
            if (izq > der) return 0;
            if (izq == der) return v[izq].r - v[izq].l + 1;
            int med = izq + (der - izq) / 2;
            return sumarIntervalos(v, izq, med) + sumarIntervalos(v, med + 1, der);
        }

    public:
        // Lee input.txt y guarda cada instruccion valida en el vector programa
        bool cargarPrograma(const std::string &ruta) {
            std::ifstream archivo(ruta.c_str());
            if (!archivo.is_open()) {
                return false;
            }

            programa.clear();
            std::string linea;
            while (std::getline(archivo, linea)) {
                std::vector<std::string> tok = dividirPalabras(linea);
                // Las lineas validas tienen 5 palabras (sin if) o 9 palabras (con if)
                if (tok.size() != 5 && tok.size() != 9) continue;
                if (tok[0] != "acc" || tok[1] != "=") continue;

                Instruccion inst;
                inst.tieneCond = false;
                inst.esMenor = false;
                inst.Y = 0;

                if (tok[3] == "+" && tok[2] == "acc") {
                    inst.esSuma = true;
                    inst.X = aLongLong(tok[4]);
                } else if (tok[3] == "-" && tok[4] == "acc") {
                    inst.esSuma = false;
                    inst.X = aLongLong(tok[2]);
                } else {
                    continue;
                }

                // Si tiene condicion, miramos si es "<" o ">" y guardamos el limite Y
                if (tok.size() == 9) {
                    if (tok[5] != "if" || tok[6] != "acc" ||
                        (tok[7] != "<" && tok[7] != ">")) {
                        continue;
                    }
                    inst.tieneCond = true;
                    inst.esMenor = (tok[7] == "<");
                    inst.Y = aLongLong(tok[8]);
                }

                programa.push_back(inst);
            }
            archivo.close();
            return !programa.empty();
        }

        // Parte 1: empieza con itemInicial y devuelve el valor final de acc
        long long resolverParte1(long long itemInicial) const {
            return simularRec(0, itemInicial);
        }

        // Parte 2: empieza desde [2026, 2026] al final y cuenta que entradas llegan ahi
        long long resolverParte2(long long itemObjetivo) const {
            std::vector<Intervalo> inicial;
            inicial.push_back(Intervalo(itemObjetivo, itemObjetivo));
            std::vector<Intervalo> validos = resolverNivel((int)programa.size() - 1, inicial);
            return sumarIntervalos(validos, 0, (int)validos.size() - 1);
        }
};

int main() {
    Almacen almacen;
    if (!almacen.cargarPrograma("input.txt")) {
        std::cerr << "Error al abrir input.txt o sin instrucciones validas" << std::endl;
        return 1;
    }

    const long long OBJETIVO = 2026;
    std::cout << "Parte 1 (ubicacion para item 2026): "
              << almacen.resolverParte1(OBJETIVO) << std::endl;
    std::cout << "Parte 2 (IDs de ubicacion que dan 2026): "
              << almacen.resolverParte2(OBJETIVO) << std::endl;

    return 0;
}