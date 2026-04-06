#include <iostream>

using namespace std;

int main() {
    // Definimos dimensiones máximas para los arreglos manuales
    int filas, variables;
    double mat[20][20];

    cout << "=== SOLUCIONADOR DE SISTEMAS (METODO DEL CUADERNO) ===" << endl;
    cout << "Ecuaciones: "; cin >> filas;
    cout << "Variables: "; cin >> variables;

    // La columna de resultados es la (variables + 1)
    int columnas = variables + 1;

    cout << "Ingresa la matriz aumentada:" << endl;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cin >> mat[i][j];
        }
    }

    // --- PROCESO DE TRANSFORMACION ---
    for (int i = 0; i < filas && i < variables; i++) {
        
        // 1. IDENTIFICAR PIVOTE (P)
        double p = mat[i][i];

        // Si el pivote es 0, buscamos intercambiar con una fila de abajo (como en el Ejercicio 6)
        if (p == 0) {
            for (int k = i + 1; k < filas; k++) {
                if (mat[k][i] != 0) {
                    for (int j = 0; j < columnas; j++) {
                        double temp = mat[i][j];
                        mat[i][j] = mat[k][j];
                        mat[k][j] = temp;
                    }
                    p = mat[i][i];
                    break;
                }
            }
        }

        // Si después del intercambio p sigue siendo 0, saltamos a la siguiente columna
        if (p == 0) continue;

        // 2. OPERACION: nLi = Li / P (Igual que en tus apuntes)
        for (int j = 0; j < columnas; j++) {
            mat[i][j] = mat[i][j] / p;
        }

        // 3. OPERACION: Hacer ceros arriba y abajo del pivote
        for (int k = 0; k < filas; k++) {
            if (k != i) { // No operamos sobre la fila del pivote actual
                double factor = mat[k][i];
                for (int j = 0; j < columnas; j++) {
                    // nLk = Lk - (factor * nLi)
                    mat[k][j] = mat[k][j] - (factor * mat[i][j]);
                }
            }
        }
    }

    // --- MOSTRAR MATRIZ FINAL ---
    cout << "\nMatriz de Transformacion Final:" << endl;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (j == variables) cout << "| ";
            // Limpieza de pequeños residuos decimales (-0.00)
            if (mat[i][j] > -1e-9 && mat[i][j] < 1e-9) mat[i][j] = 0;
            cout << mat[i][j] << "\t";
        }
        cout << endl;
    }

    // --- ANALISIS DE RESULTADOS ---
    bool incompatible = false;
    for (int i = 0; i < filas; i++) {
        bool cerosEnVariables = true;
        for (int j = 0; j < variables; j++) {
            if (mat[i][j] != 0) cerosEnVariables = false;
        }
        // Si detecta 0 = 1 (como en tu Ejercicio 1)
        if (cerosEnVariables && mat[i][variables] != 0) {
            incompatible = true;
        }
    }

    if (incompatible) {
        cout << "\nRESULTADO: No tiene solucion, es incompatible (0 = numero)." << endl;
    } else {
        cout << "\nRESULTADO: Proceso terminado exitosamente." << endl;
    }

    return 0;
}