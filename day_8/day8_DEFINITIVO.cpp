/* Uso de IA:

 * El principal obstáculo de este problema es que simular la generación de la
 * cadena paso a paso resulta inviable cuando las posiciones alcanzan órdenes
 * de 10^14, además de los posibles problemas de precisión (sqrt) y overflow
 * al operar con índices tan grandes.
 *
 * Para mejorar la solución propia, se consultó a la IA sobre:
 * 
 * - Revisar y afinar el enfoque de reducción inversa (divide y vencerás) para
 *   retroceder desde la posición objetivo hasta la semilla sin expandir la cadena.
 * 
 * - Prevenir errores de redondeo y desbordamiento numérico.
 * 
 * -Prompts utilizados:
 *  1) ¿Cómo encuentro la letra exacta de una posición sin generar todo el string?
 *  2) Según la rúbrica que te he adjuntado, ¿tengo correctamente el código?
 *  Compilado y probado con day8.txt:
 *   Parte 1 --> Contraseña inicial: gvcnrpvcfwrngvcn
 *   Parte 2 --> Contraseña actualizada: gnfwrrncvgnfrpvg
 */
#include <iostream>
#include <fstream>
#include <string>
#include "day8_DEFINITIVO.h"

using namespace std;

// Limpia el texto que va después de ':' y elimina espacios/saltos sobrantes
string limpiarValor(const string& linea) {
    size_t pos = linea.find(':');
    string parte = (pos != string::npos) ? linea.substr(pos + 1) : linea;
    size_t inicio = parte.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) {
        return "";
    }
    size_t fin = parte.find_last_not_of(" \t\r\n");
    return parte.substr(inicio, fin - inicio + 1);
}

int main(int argc, char* argv[]) {
    string seed;
    long long inicio;
    long long longitud;

    if (argc >= 2) {
        ifstream archivo(argv[1]);
        if (!archivo.is_open()) {
            cerr << "No se pudo abrir el archivo: " << argv[1] << endl;
            return 1;
        }

        string lineaSeed, lineaInicio, lineaLongitud;
        if (!getline(archivo, lineaSeed) ||
            !getline(archivo, lineaInicio) ||
            !getline(archivo, lineaLongitud)) {
            cerr << "Error: El archivo no contiene los 3 parametros requeridos." << endl;
            return 1;
        }

        seed = limpiarValor(lineaSeed);
        inicio = stoll(limpiarValor(lineaInicio));
        longitud = stoll(limpiarValor(lineaLongitud));
    } else {
        cout << "Seed: ";
        cin >> seed;
        cout << "Password start: ";
        cin >> inicio;
        cout << "Password length: ";
        cin >> longitud;
    }

    long long desplazamiento = 100000000000000LL;
    WordPassSolver solver(seed);

    cout << "Contrasena inicial: " << solver.generarPassword(inicio, longitud) << endl;
    cout << "Contrasena actualizada: " << solver.generarPassword(inicio + desplazamiento, longitud) << endl;

    return 0;
}