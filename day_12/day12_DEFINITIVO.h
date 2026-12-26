#ifndef DAY12_DEFINITIVO_H
#define DAY12_DEFINITIVO_H

#include <iostream>
#include <string>

using namespace std;

// Puertas: 0 = Norte (N), 1 = Este (E), 2 = Sur (S), 3 = Oeste (W)
const int N_PUERTAS = 4;
const long long INF = 4000000000000000000LL;

struct Habitacion {
    char nombre;
    int tam;              // Lado del cuadrado 
    string* rec;          // Cuadrícula recursiva (tam x tam)
    string* mun;          // Cuadrícula mundane (tam x tam)
    long long dist[4][4]; // Distancias mínimas entre puertas (N, E, S, W) en el nivel actual
    int pR[4], pC[4];     // Coordenadas de las 4 puertas en modo mundane

    Habitacion() : nombre(0), tam(0), rec(nullptr), mun(nullptr) {
        for (int i = 0; i < 4; i++) {
            pR[i] = pC[i] = -1;
            for (int j = 0; j < 4; j++) dist[i][j] = INF;
        }
    }

    ~Habitacion() {
        delete[] rec;
        delete[] mun;
    }
};

struct NodoCola {
    int r, c;
    NodoCola* sig;
    NodoCola(int f, int col) : r(f), c(col), sig(nullptr) {}
};

class ColaBFS {
private:
    NodoCola* frente;
    NodoCola* fin;
public:
    ColaBFS() : frente(nullptr), fin(nullptr) {}
    ~ColaBFS() { while (!vacia()) desencolar(); }
    bool vacia() const { return frente == nullptr; }
    void encolar(int r, int c) {
        NodoCola* n = new NodoCola(r, c);
        if (!fin) frente = fin = n;
        else { fin->sig = n; fin = n; }
    }
    void desencolar() {
        if (!frente) return;
        NodoCola* aux = frente;
        frente = frente->sig;
        if (!frente) fin = nullptr;
        delete aux;
    }
    int r() const { return frente->r; }
    int c() const { return frente->c; }
};

inline bool calcularNivelBase(Habitacion& h) {
    int n = h.tam;
    if (n <= 0 || h.mun == nullptr) {
        cerr << "Error: habitacion '" << h.nombre << "' vacia o mal leida." << endl;
        return false;
    }

    for (int i = 0; i < n; i++) {
        if (h.mun[0][i] == '.')     { h.pR[0] = 0;     h.pC[0] = i; }     // N
        if (h.mun[i][n - 1] == '.') { h.pR[1] = i;     h.pC[1] = n - 1; } // E
        if (h.mun[n - 1][i] == '.') { h.pR[2] = n - 1; h.pC[2] = i; }     // S
        if (h.mun[i][0] == '.')     { h.pR[3] = i;     h.pC[3] = 0; }     // W
    }

    for (int p = 0; p < 4; p++) {
        if (h.pR[p] == -1 || h.pC[p] == -1) {
            cerr << "Error: habitacion '" << h.nombre << "' sin puerta en direccion " << p << endl;
            return false;
        }
    }

    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};

    int** d = new int*[n];
    for (int i = 0; i < n; i++) d[i] = new int[n];

    for (int p = 0; p < 4; p++) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                d[i][j] = -1;

        ColaBFS cola;
        d[h.pR[p]][h.pC[p]] = 0;
        cola.encolar(h.pR[p], h.pC[p]);

        while (!cola.vacia()) {
            int cr = cola.r();
            int cc = cola.c();
            cola.desencolar();

            for (int dir = 0; dir < 4; dir++) {
                int nr = cr + dr[dir];
                int nc = cc + dc[dir];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                    if (h.mun[nr][nc] == '.' && d[nr][nc] == -1) {
                        d[nr][nc] = d[cr][cc] + 1;
                        cola.encolar(nr, nc);
                    }
                }
            }
        }

        for (int q = 0; q < 4; q++) {
            if (d[h.pR[q]][h.pC[q]] != -1) {
                h.dist[p][q] = d[h.pR[q]][h.pC[q]];
            }
        }
    }

    for (int i = 0; i < n; i++) delete[] d[i];
    delete[] d;
    return true;
}

inline void expandirNivel(Habitacion* habs, int numHabs, int mapaIdx[256]) {
    int n = habs[0].tam;
    int totalNodos = n * n * 4;
    long long* distNodo = new long long[totalNodos];
    bool* visitado = new bool[totalNodos];

    long long prevDist[128][4][4];
    for (int k = 0; k < numHabs; k++) {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                prevDist[k][i][j] = habs[k].dist[i][j];
    }

    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};
    int opuesta[4] = {2, 3, 0, 1};

    for (int k = 0; k < numHabs; k++) {
        Habitacion& h = habs[k];
        int extR[4], extC[4];
        bool okPuertas = true;
        for (int p = 0; p < 4; p++) {
            if (h.pR[p] == -1 || h.pC[p] == -1) {
                okPuertas = false;
                break;
            }
            extR[p] = h.pR[p];
            extC[p] = h.pC[p];
        }
        if (!okPuertas) continue;

        for (int origenP = 0; origenP < 4; origenP++) {
            for (int i = 0; i < totalNodos; i++) {
                distNodo[i] = INF;
                visitado[i] = false;
            }

            int start = (extR[origenP] * n + extC[origenP]) * 4 + origenP;
            if (start < 0 || start >= totalNodos) continue;
            distNodo[start] = 0;

            for (int iter = 0; iter < totalNodos; iter++) {
                int u = -1;
                long long mejor = INF;
                for (int i = 0; i < totalNodos; i++) {
                    if (!visitado[i] && distNodo[i] < mejor) {
                        mejor = distNodo[i];
                        u = i;
                    }
                }
                if (u == -1) break;
                visitado[u] = true;

                int ur = (u / 4) / n;
                int uc = (u / 4) % n;
                int up = u % 4;

                if (ur < 0 || ur >= n || uc < 0 || uc >= (int)h.rec[ur].size()) {
                    continue;
                }

                int subIdx = mapaIdx[(unsigned char)h.rec[ur][uc]];
                if (subIdx == -1) {
                    cerr << "Error: habitacion desconocida '" << h.rec[ur][uc]
                         << "' dentro de '" << h.nombre << "'" << endl;
                    continue;
                }

                for (int vp = 0; vp < 4; vp++) {
                    long long w = prevDist[subIdx][up][vp];
                    if (w < INF) {
                        int v = (ur * n + uc) * 4 + vp;
                        if (distNodo[u] + w < distNodo[v]) {
                            distNodo[v] = distNodo[u] + w;
                        }
                    }
                }

                int nr = ur + dr[up];
                int nc = uc + dc[up];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                    int v = (nr * n + nc) * 4 + opuesta[up];
                    if (distNodo[u] + 1 < distNodo[v]) {
                        distNodo[v] = distNodo[u] + 1;
                    }
                }
            }

            for (int destP = 0; destP < 4; destP++) {
                int target = (extR[destP] * n + extC[destP]) * 4 + destP;
                h.dist[origenP][destP] = distNodo[target];
            }
        }
    }

    delete[] distNodo;
    delete[] visitado;
}

#endif