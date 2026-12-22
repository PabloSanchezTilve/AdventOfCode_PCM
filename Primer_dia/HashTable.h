#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        // Cambiamos la suma ASCII de la practica por un hash polinomico (base 131)
        // para que claves con los mismos digitos (ej. "12" y "21") no colisionen siempre.
        // unsigned char evita que salgan indices negativos.
        int h(std::string key) {
            unsigned long long hash = 0;
            for (size_t i = 0; i < key.length(); i++) {
                hash = (hash * 131 + static_cast<unsigned char>(key.at(i))) % max;
            }
            return static_cast<int>(hash);
        }

        // Inserta e en el ranking de 3 si mejora a alguno de los que ya hay.
        // Si buscarMayor es true ordena de mayor a menor; si es false, de menor a mayor.
        void actualizarTop3(std::string keys[3], V vals[3], int& cantidad,
                            const TableEntry<V>& e, bool buscarMayor) {
            // Buscamos en que posicion del ranking iria esta entrada
            int pos = cantidad;
            while (pos > 0 && (buscarMayor ? e.value > vals[pos - 1]
                                           : e.value < vals[pos - 1])) {
                pos--;
            }
            // Si entra entre los 3 primeros, corremos hacia atras los de debajo
            if (pos < 3) {
                if (cantidad < 3) {
                    cantidad++;
                }
                for (int t = cantidad - 1; t > pos; t--) {
                    keys[t] = keys[t - 1];
                    vals[t] = vals[t - 1];
                }
                keys[pos] = e.key;
                vals[pos] = e.value;
            }
        }

    public:
        HashTable(int size = 10007) {
            if (size <= 0) {
                throw std::runtime_error("Invalid HashTable size");
            }
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[max];
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        // Inserta clave nueva al principio de su cubeta; si ya existe lanza excepcion
        void insert(std::string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);
            if (table[pos].search(entry) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[pos].prepend(entry);
            n++;
        }

        // Devuelve el valor asociado a la clave (o lanza error si no esta)
        V search(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[pos].get(idx).value;
        }

        // Borra la clave, resta 1 al contador y devuelve su valor
        V remove(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            V val = table[pos].get(idx).value;
            table[pos].remove(idx);
            n--;
            return val;
        }

        // Funciones nuevas para este ejercicio

        // Si la clave ya existe le suma delta; si no, la inserta con delta.
        // Asi no hace falta ir usando try/catch con remove e insert para contar.
        void increment(std::string key, V delta) {
            int pos = h(key);
            TableEntry<V> entry(key, delta);
            int idx = table[pos].search(entry);
            if (idx != -1) {
                // La sacamos y la volvemos a meter actualizada al principio
                V updated = table[pos].get(idx).value + delta;
                table[pos].remove(idx);
                table[pos].prepend(TableEntry<V>(key, updated));
                return;
            }
            // Primera vez que aparece esta clave
            table[pos].prepend(entry);
            n++;
        }

        // Recorre todas las cubetas una sola vez para sacar los 3 maximos y los 3 minimos
        // sin tener que ordenar ni borrar nada de la tabla.
        void obtenerTop3YMin3(std::string maxKeys[3], V maxVals[3], int& nMax,
                               std::string minKeys[3], V minVals[3], int& nMin) {
            nMax = 0;
            nMin = 0;
            for (int i = 0; i < max; i++) {
                int bucketSize = table[i].size();
                for (int j = 0; j < bucketSize; j++) {
                    TableEntry<V> entry = table[i].get(j);
                    actualizarTop3(maxKeys, maxVals, nMax, entry, true);
                    actualizarTop3(minKeys, minVals, nMin, entry, false);
                }
            }
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &ht) {
            out << "HashTable [entries: " << ht.n << ", capacity: " << ht.max << "]\n";
            for (int i = 0; i < ht.max; i++) {
                out << "--- Cubeta " << i << " ---\n";
                out << ht.table[i] << "\n";
            }
            return out;
        }
};

#endif