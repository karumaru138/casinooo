#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>

using namespace std;

// Función para simular un giro de ruleta (0-36)
int girarRuleta() {
    return rand() % 37; // Números del 0 al 36
}

// Función para determinar el color (0: verde, 1: rojo, 2: negro)
int obtenerColor(int numero) {
    if (numero == 0) return 0;
    return (numero % 2 == 0) ? 1 : 2;
}

// Función para convertir un color a string (solo para visualización)
string colorToString(int color) {
    if (color == 0) return "Verde";
    if (color == 1) return "Rojo";
    return "Negro";
}

int main() {
    srand(time(0)); // Inicializar semilla aleatoria

    int giros = 100000; // Total de giros a simular
    vector<int> colores; // Almacena el historial de colores

    int victorias = 0;
    int apuestasTotales = 0;

    for (int i = 0; i < giros; i++) {
        int numero = girarRuleta();
        int color = obtenerColor(numero);
        colores.push_back(color);

        // Si hay suficientes giros para analizar patrones de 4 colores
        if (colores.size() >= 12) { // 3 repeticiones de un patrón de 4 colores
            vector<int> ultimos12(colores.end() - 12, colores.end());

            // Extraemos los 3 últimos patrones de 4 colores
            vector<int> patron1(ultimos12.begin(), ultimos12.begin() + 4);
            vector<int> patron2(ultimos12.begin() + 4, ultimos12.begin() + 8);
            vector<int> patron3(ultimos12.begin() + 8, ultimos12.begin() + 12);

            // Verificamos si los 3 patrones son iguales
            bool patronRepetido = (patron1 == patron2 && patron2 == patron3);

            if (patronRepetido) {
                // Apostamos al color contrario del último elemento del patrón
                int ultimoColor = patron3.back();
                if (ultimoColor != 0) { // No apostamos si el último fue verde
                    int colorApostado = (ultimoColor == 1) ? 2 : 1; // Apostamos al contrario
                    apuestasTotales++;

                    // Simulamos el siguiente giro
                    int nuevoNumero = girarRuleta();
                    int nuevoColor = obtenerColor(nuevoNumero);

                    if (nuevoColor == colorApostado) {
                        victorias++;
                    }

                    i++; // Avanzamos un giro adicional (por la apuesta)
                }
            }
        }
    }

    // Resultados
    cout << "Total de giros simulados: " << giros << endl;
    cout << "Total de apuestas realizadas: " << apuestasTotales << endl;
    cout << "Victorias: " << victorias << endl;
    if (apuestasTotales > 0) {
        cout << "Tasa de éxito: " << (static_cast<float>(victorias) / apuestasTotales * 100) << "%" << endl;
    }
    else {
        cout << "No se realizaron apuestas." << endl;
    }

    return 0;
}