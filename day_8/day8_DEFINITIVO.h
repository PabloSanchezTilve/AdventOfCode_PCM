#ifndef DAY8_DEFINITIVO_H
#define DAY8_DEFINITIVO_H

#include <string>
#include <cmath>

using namespace std;

class WordPassSolver {
    private:
        string seed;

        char obtenerCaracter(long long pos) const {
            long long lenSeed = static_cast<long long>(seed.size());
            __int128 p = pos;

            while (p > lenSeed) {
                __int128 diff = p - lenSeed;
                long double aprox = sqrt(static_cast<long double>(2 * diff));
                __int128 k = static_cast<__int128>(aprox);

                while (lenSeed + k * (k + 1) / 2 < p) {
                    k++;
                }
                while (k > 1 && lenSeed + (k - 1) * k / 2 >= p) {
                    k--;
                }

                __int128 prevLen = lenSeed + (k - 1) * k / 2;
                p = prevLen + 2 * k - p;
            }

            return seed[static_cast<size_t>(p - 1)];
        }

    public:
        WordPassSolver(const string& semilla) : seed(semilla) {}

        string generarPassword(long long inicio, long long longitud) const {
            string resultado;
            resultado.reserve(static_cast<size_t>(longitud));

            for (long long i = 0; i < longitud; i++) {
                resultado.push_back(obtenerCaracter(inicio + i));
            }

            return resultado;
        }
};

#endif