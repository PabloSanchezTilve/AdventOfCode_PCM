/*
 * Advent of Code 2026 - Dia 5: Rhythmic Factory
 *
 * Tecnicas:
 *   - Grafo implicito (BFS) con cola FIFO sobre std::vector e indice de lectura.
 *   - Tabla hash de las practicas (HashTable<V> en dia5.h) en Parte 1.
 *   - Vector booleano de acceso directo en [0, 9999] en Parte 2.
 *
 * Bibliotecas usadas: dia5.h, <climits>, <fstream>, <iostream>,
 *                     <string> y <vector>.
 *
 * Uso responsable de IA:
 *   - Herramienta: Gemini.
 *   - Apoyo recibido: agrupacion de las clases de practicas en dia5.h y
 *     simplificacion del programa principal del Dia 5 en dia5.cpp.
 
 *   - Prompt utilizado: "Reune las clases necesarias de las practicas en un
 *     unico fichero dia5.h y ayudame a plantear la solucion de este ejercicio en
 *     un .cpp aparte, lo mas simple y eficiente posible, con pocas funciones,
 *     y sin acentos ni caracteres especiales."
 
 *   - Verificacion y adaptacion: partiendo de las clases de practicas (Node, List, ListLinked, Dict, TableEntry y HashTable), se reunieron
 *     en dia5.h dejando el #include como ruta relativa en la misma carpeta. 
 *     Compilado y probado con el ejemplo del enunciado y con day5.txt:
 *     Test ejemplo -> Parte 1: 4268 | Parte 2: 35332647
 *     day5.txt     -> Parte 1 (<= 3 pulsaciones): 19953 ([N] numeros distintos)
 *                     Parte 2 (max. 4 digitos): 39567867 (8527 numeros distintos)
 */

#include "dia5.h"

#include <climits>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Boton {
    char tipo;       // '+', '*', '/', 'r', 'o', 'b'
    long long num;
    std::string a;
    std::string b;
};

struct Estado {
    long long valor;
    int pasos;
};

struct Resultado {
    long long suma;
    int distintos;
};

// Aplica un boton a v sin superar tope; devuelve false si excede limite u overflow
bool aplicarBoton(long long v, const Boton& b, long long tope, long long& out) {
    if (b.tipo == '+') {
        std::string s = (v == 0) ? b.a : std::to_string(v) + b.a;
        try {
            out = std::stoll(s);
        } catch (...) {
            return false;
        }
        return out <= tope;
    }
    if (b.tipo == '*') {
        if (v == 0 || b.num == 0) {
            out = 0;
            return true;
        }
        if (v > tope / b.num) return false;
        out = v * b.num;
        return true;
    }
    if (b.tipo == '/') {
        if (b.num == 0) return false;
        out = v / b.num;
        return true;
    }
    if (b.tipo == 'r') {
        if (b.a.empty()) return false;
        std::string s = std::to_string(v);
        std::string res;
        for (std::size_t i = 0; i < s.size(); ) {
            if (i + b.a.size() <= s.size() && s.compare(i, b.a.size(), b.a) == 0) {
                res += b.b;
                i += b.a.size();
            } else {
                res.push_back(s[i++]);
            }
        }
        try {
            out = std::stoll(res);
        } catch (...) {
            return false;
        }
        return out <= tope;
    }
    if (b.tipo == 'o') {
        long long res = 0;
        long long mult = 1;
        long long x = v;
        while (x > 0) {
            long long d = x % 8;
            if (d > 0 && (mult > tope / d || res > tope - d * mult)) return false;
            res += d * mult;
            x /= 8;
            if (x > 0) {
                if (mult > tope / 10) return false;
                mult *= 10;
            }
        }
        out = res;
        return true;
    }
    if (b.tipo == 'b') {
        out = v / 10;
        return true;
    }
    return false;
}

// Parte 1: sin limite de digitos (max 3 pulsaciones) -> BFS + HashTable
Resultado parte1(const std::vector<Boton>& botones, int maxPasos = 3) {
    HashTable<int> vis(503);
    std::vector<Estado> cola;
    std::size_t ini = 0;
    long long suma = 0;

    vis.insert("0", 0);
    if (maxPasos > 0) cola.push_back({0, 0});

    while (ini < cola.size()) {
        Estado act = cola[ini++];
        for (const Boton& b : botones) {
            long long sig = 0;
            if (!aplicarBoton(act.valor, b, LLONG_MAX, sig)) continue;
            try {
                vis.insert(std::to_string(sig), act.pasos + 1);
                suma += sig;
                if (act.pasos + 1 < maxPasos) cola.push_back({sig, act.pasos + 1});
            } catch (const std::runtime_error&) {
                // Clave ya visitada
            }
        }
    }
    return {suma, vis.entries()};
}

// Parte 2: dominio [0, 9999] -> BFS + vector<bool> O(1)
Resultado parte2(const std::vector<Boton>& botones, int limite = 9999) {
    std::vector<bool> vis(static_cast<std::size_t>(limite + 1), false);
    std::vector<int> cola;
    std::size_t ini = 0;
    long long suma = 0;
    int distintos = 1; // incluye el 0

    vis[0] = true;
    cola.push_back(0);

    while (ini < cola.size()) {
        int act = cola[ini++];
        for (const Boton& b : botones) {
            long long sig = 0;
            if (!aplicarBoton(act, b, limite, sig)) continue;
            std::size_t idx = static_cast<std::size_t>(sig);
            if (!vis[idx]) {
                vis[idx] = true;
                suma += sig;
                ++distintos;
                cola.push_back(static_cast<int>(sig));
            }
        }
    }
    return {suma, distintos};
}

int main(int argc, char* argv[]) {
    // Test del enunciado: [9] [*9] [/2] [1->9] [oct] [bksp]
    std::vector<Boton> ejemplo = {
        {'+', 0, "9", ""}, {'*', 9, "", ""}, {'/', 2, "", ""},
        {'r', 0, "1", "9"}, {'o', 0, "", ""}, {'b', 0, "", ""}
    };
    Resultado t1 = parte1(ejemplo);
    Resultado t2 = parte2(ejemplo);
    std::cout << "[Test ejemplo - esperado: 4268 y 35332647]\n"
              << "Botones cargados: " << ejemplo.size() << "\n"
              << "Parte 1 (<= 3 pulsaciones): " << t1.suma << " (" << t1.distintos << " numeros distintos)\n"
              << "Parte 2 (max. 4 digitos):   " << t2.suma << " (" << t2.distintos << " numeros distintos)\n\n";

    std::string ruta = (argc > 1) ? argv[1] : "day5.txt";
    std::ifstream f(ruta);
    if (!f.is_open()) {
        std::cerr << "No se pudo abrir '" << ruta << "'.\n";
        return 1;
    }

    std::string contenido, linea;
    while (std::getline(f, linea)) contenido += linea + ' ';

    std::vector<Boton> botones;
    for (std::size_t pos = 0; (pos = contenido.find('[', pos)) != std::string::npos; ) {
        std::size_t fin = contenido.find(']', pos + 1);
        if (fin == std::string::npos) {
            std::cerr << "Formato de botones invalido.\n";
            return 1;
        }

        std::string s;
        for (char c : contenido.substr(pos + 1, fin - pos - 1)) {
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') s.push_back(c);
        }
        pos = fin + 1;
        if (s.empty()) continue;

        Boton b = {};
        std::size_t flecha = s.find("->");
        if (s == "oct") b.tipo = 'o';
        else if (s == "bksp") b.tipo = 'b';
        else if (s[0] == '*') { b.tipo = '*'; b.num = std::stoll(s.substr(1)); }
        else if (s[0] == '/') { b.tipo = '/'; b.num = std::stoll(s.substr(1)); }
        else if (flecha != std::string::npos) {
            b.tipo = 'r';
            b.a = s.substr(0, flecha);
            b.b = s.substr(flecha + 2);
        } else {
            b.tipo = '+';
            b.a = s;
        }
        botones.push_back(b);
    }

    if (botones.empty()) {
        std::cerr << "No se encontraron botones en '" << ruta << "'.\n";
        return 1;
    }

    Resultado r1 = parte1(botones);
    Resultado r2 = parte2(botones);
    std::cout << "[Entrada real: " << ruta << "]\n"
              << "Botones cargados: " << botones.size() << "\n"
              << "Parte 1 (<= 3 pulsaciones): " << r1.suma << " (" << r1.distintos << " numeros distintos)\n"
              << "Parte 2 (max. 4 digitos):   " << r2.suma << " (" << r2.distintos << " numeros distintos)\n";
    return 0;
}
