#include <iostream>
#include <cstdlib> // Para rand() y srand()
#include <ctime>   // Para time()

// Algoritmo de ordenamiento Selection Sort
void SelectionSort(int* arreglo, int tamanio) {
    for (int i = 0; i < tamanio - 1; ++i) {
        int indiceMinimo = i;

        // Buscar el elemento mínimo en la porción no ordenada
        for (int j = i + 1; j < tamanio; ++j) {
            if (arreglo[j] < arreglo[indiceMinimo]) {
                indiceMinimo = j;
            }
        }

        // Intercambiar el mínimo encontrado con el elemento actual (i)
        if (indiceMinimo != i) {
            int auxiliar = arreglo[i];
            arreglo[i] = arreglo[indiceMinimo];
            arreglo[indiceMinimo] = auxiliar;
        }
    }
}

// Función auxiliar para imprimir el arreglo
void ImprimirArreglo(const int* arreglo, int tamanio) {
    std::cout << "[ ";
    for (int i = 0; i < tamanio; ++i) {
        std::cout << arreglo[i] << (i < tamanio - 1 ? ", " : " ");
    }
    std::cout << "]\n";
}

// Función que maneja la lógica completa de la Opción 1
void SelectionSortMenu() {
    int tamanio;
    std::cout << "--- PARTE 1: SELECTION SORT ---\n";
    std::cout << "Ingresa el tamanio del arreglo: ";
    std::cin >> tamanio;

    if (tamanio <= 0) {
        std::cout << "El tamanio debe ser mayor a 0.\n";
        return;
    }

    // 1. Creación del arreglo dinámico
    int* arreglo = new int[tamanio];

    // Llenar el arreglo con enteros aleatorios (entre 1 y 100)
    for (int i = 0; i < tamanio; ++i) {
        arreglo[i] = (std::rand() % 100) + 1;
    }

    // 2. Imprimir antes de ordenar
    std::cout << "\nArreglo original (desordenado):\n";
    ImprimirArreglo(arreglo, tamanio);

    // 3. Ejecutar Selection Sort
    SelectionSort(arreglo, tamanio);

    // 4. Imprimir después de ordenar
    std::cout << "\nArreglo ordenado:\n";
    ImprimirArreglo(arreglo, tamanio);

    // 5. Liberar memoria
    delete[] arreglo;
    arreglo = nullptr;

    std::cout << "\nMemoria liberada correctamente.\n";
}

int main() {
    // Inicializar la semilla para los números aleatorios
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int opcion;

    do {
        // Mostrar el menú principal
        std::cout << "=========================================\n";
        std::cout << "   ESTRUCTURAS DE DATOS - PRACTICA 02    \n";
        std::cout << "=========================================\n";
        std::cout << "1.- Selection Sort\n";
        std::cout << "2.- Lista Ligada\n";
        std::cout << "3.- Salir\n";
        std::cout << "Elige una opcion: ";

        std::cin >> opcion;
        std::cout << "\n";

        switch (opcion) {
        case 1:
            SelectionSortMenu();
            break;

        case 2:
            std::cout << ">> Has seleccionado: Lista Ligada.\n";
            // Lógica de Lista Ligada en el futuro
            break;

        case 3:
            std::cout << "Saliendo del programa...\n";
            break;

        default:
            std::cout << "Opcion no valida. Por favor, intenta de nuevo.\n";
            break;
        }

        std::cout << "\n";

    } while (opcion != 3);

    return 0;
}