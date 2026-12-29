/* Uso de IA:
 * El principal obstáculo de este problema es que el mapa final tras 8 expansiones
 * recursivas es gigantesco y no cabe en memoria. Sin embargo, cada habitación
 * tiene exactamente una puerta en cada uno de sus 4 muros exteriores (N, E, S, W).
 *
 * Se consultó a la IA en:
 * - Plantear la resolución mediante Programación Dinámica por niveles
 * - Añadir comprobaciones de seguridad para evitar accesos fuera de rango en
 *   caso de caracteres o puertas no válidas.
 * - Resolución de errores al compilar
 * 
 * -Prompts utilizados:
 *  1) Si hay que expandir el mapa 8 veces se hace gigante y no me cabe en memoria. ¿Cómo lo puedo plantear en C++?
 *  2) Al ejecutarlo con day12.txt me está dando "Segmentation fault", ¿por qué puede ser?
 *  Compilado y probado con day12.txt
 *  Respuesta introduciendo day12.txt --> Pasos mínimos (tras 8 expansiones recursivas) = 940915655951060
 */

#include <iostream>
#include <fstream>
#include <string>
#include "day12_DEFINITIVO.h"

using namespace std;

int main(int argc, char* argv[]) {
    istream* in = &cin;
    ifstream archivo;
    if (argc >= 2) {
        archivo.open(argv[1]);
        if (!archivo.is_open()) {
            cerr << "No se pudo abrir el archivo: " << argv[1] << endl;
            return 1;
        }
        in = &archivo;
    } else {
        cout << "Introduce el esquema del taller (EOF / Ctrl+D para terminar):" << endl;
    }

    Habitacion habs[128];
    int mapaIdx[256];
    for (int i = 0; i < 256; i++) mapaIdx[i] = -1;
    int numHabs = 0;

    string linea;
    while (getline(*in, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.find("Room \"") == 0 && linea.size() >= 7) {
            char nombre = linea[6];
            Habitacion& h = habs[numHabs];
            h.nombre = nombre;
            mapaIdx[(unsigned char)nombre] = numHabs;

            while (getline(*in, linea)) {
                if (!linea.empty() && linea.back() == '\r') linea.pop_back();
                if (!linea.empty()) break;
            }

            // Leer bloque recursivo 
            string temp[100];
            int filas = 0;
            if (!linea.empty()) {
                temp[filas++] = linea;
            }
            while (getline(*in, linea)) {
                if (!linea.empty() && linea.back() == '\r') linea.pop_back();
                if (linea.empty()) break;
                temp[filas++] = linea;
            }
            h.tam = filas;
            h.rec = new string[filas];
            for (int i = 0; i < filas; i++) h.rec[i] = temp[i];

            // Leer bloque mundane (saltando líneas en blanco)
            h.mun = new string[filas];
            int f2 = 0;
            while (f2 < filas && getline(*in, linea)) {
                if (!linea.empty() && linea.back() == '\r') linea.pop_back();
                if (linea.empty()) continue;
                h.mun[f2++] = linea;
            }
            numHabs++;
        }
    }

    if (numHabs == 0 || mapaIdx[(unsigned char)'T'] == -1) {
        cerr << "Error: no se encontro la habitacion raiz 'T'." << endl;
        return 1;
    }

    // Nivel 0: habitaciones en modo mundane
    for (int k = 0; k < numHabs; k++) {
        if (!calcularNivelBase(habs[k])) {
            return 1;
        }
    }

    int idxT = mapaIdx[(unsigned char)'T'];

    expandirNivel(habs, numHabs, mapaIdx);
    cout << "Pasos minimos (sin expansiones recursivas extra): " << habs[idxT].dist[3][1] << endl;

    for (int exp = 0; exp < 8; exp++) {
        expandirNivel(habs, numHabs, mapaIdx);
    }

    cout << "Pasos minimos (tras 8 expansiones recursivas): " << habs[idxT].dist[3][1] << endl;

    return 0;
}