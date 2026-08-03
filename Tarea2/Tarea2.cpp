#include <iostream>
#include <cstdlib> // Para std::rand() y std::srand()
#include <ctime>   // Para std::time()

// Clase Nodo
class Nodo {
private:
    int   _value;   // el dato que almacena
    Nodo* _next;    // puntero al siguiente nodo (nullptr si es el ultimo)
    int   _index;   // posicion que ocupa dentro de la lista

public:
    // Constructor por defecto
    Nodo() {
        _value = 0;
        _next = nullptr;
        _index = 0;
    }

    // Constructor con parametros
    Nodo(int value, Nodo* next, int index) {
        _value = value;
        _next = next;
        _index = index;
    }

    // Getters y Setters
    int GetValue() { return _value; }
    void SetValue(int value) { _value = value; }

    Nodo* GetNext() { return _next; }
    void SetNext(Nodo* next) { _next = next; }

    int GetIndex() { return _index; }
    void SetIndex(int index) { _index = index; }
};

// Clase LinkedList
class LinkedList {
private:
    Nodo* head;
    int size;

public:
    LinkedList() {
        head = nullptr;
        size = 0;
    }

    // Destructor: libera todos los nodos de la memoria
    ~LinkedList() {
        Nodo* actual = head;
        while (actual != nullptr) {
            Nodo* siguiente = actual->GetNext();
            delete actual;
            actual = siguiente;
        }
    }

    void Add(int value) {
        if (head == nullptr) {
            head = new Nodo(value, nullptr, 0);
        }
        else {
            Nodo* actual = head;
            // Recorremos hasta el ultimo nodo
            while (actual->GetNext() != nullptr) {
                actual = actual->GetNext();
            }
            // Creamos el nuevo nodo con el _index correspondiente (índice del anterior + 1)
            Nodo* nuevoNodo = new Nodo(value, nullptr, actual->GetIndex() + 1);
            actual->SetNext(nuevoNodo);
        }
        size++;
    }

    int GetAt(int index) {
        // Manejo del caso de un índice inválido sin que el programa se caiga
        if (index < 0 || index >= size) {
            std::cout << " [Error] Indice " << index << " fuera de rango." << std::endl;
            return -1; // Valor para error
        }

        Nodo* actual = head;
        while (actual != nullptr) {
            if (actual->GetIndex() == index) {
                return actual->GetValue();
            }
            actual = actual->GetNext();
        }
        return -1;
    }

    int GetSize() {
        return size;
    }

    void Print() {
        if (head == nullptr) {
            std::cout << "La lista esta vacia." << std::endl;
            return;
        }
        Nodo* actual = head;
        while (actual != nullptr) {
            std::cout << "Indice [" << actual->GetIndex() << "] -> Valor: " << actual->GetValue() << std::endl;
            actual = actual->GetNext();
        }
    }

    void SelectionSort() {
        if (head == nullptr || head->GetNext() == nullptr) return; // Nada que ordenar

        for (Nodo* i = head; i->GetNext() != nullptr; i = i->GetNext()) {
            Nodo* minNodo = i;
            for (Nodo* j = i->GetNext(); j != nullptr; j = j->GetNext()) {
                if (j->GetValue() < minNodo->GetValue()) {
                    minNodo = j;
                }
            }
            // Intercambiamos solo los valores para mantener intacta la estructura y los índices
            if (minNodo != i) {
                int temp = i->GetValue();
                i->SetValue(minNodo->GetValue());
                minNodo->SetValue(temp);
            }
        }
    }
};

// Funciones del Array Selection Sort
void SelectionSortArray(int* arreglo, int tamanio) {
    for (int i = 0; i < tamanio - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < tamanio; ++j) {
            if (arreglo[j] < arreglo[minIndex]) {
                minIndex = j;
            }
        }
        // Intercambio
        if (minIndex != i) {
            int temp = arreglo[i];
            arreglo[i] = arreglo[minIndex];
            arreglo[minIndex] = temp;
        }
    }
}

void EjecutarSeccion1() {
    std::cout << "\n--- Parte 1: Selection Sort (Arreglo) ---\n";
    int tamanio;
    std::cout << "Ingresa el tamano del arreglo: ";
    std::cin >> tamanio;

    if (tamanio <= 0) {
        std::cout << "Tamano no valido." << std::endl;
        return;
    }

    // Creacion de arreglo dinamico
    int* arreglo = new int[tamanio];

    // Llenado aleatorio
    for (int i = 0; i < tamanio; ++i) {
        arreglo[i] = std::rand() % 100; // Numeros entre 0 y 99
    }

    std::cout << "\nArreglo ANTES de ordenar:\n[ ";
    for (int i = 0; i < tamanio; ++i) std::cout << arreglo[i] << " ";
    std::cout << "]\n";

    // Llamada al algoritmo de ordenamiento
    SelectionSortArray(arreglo, tamanio);

    std::cout << "Arreglo DESPUES de ordenar:\n[ ";
    for (int i = 0; i < tamanio; ++i) std::cout << arreglo[i] << " ";
    std::cout << "]\n";

    // CONDICIÓN OBLIGATORIA: Liberar memoria
    delete[] arreglo;
    std::cout << "\n(Memoria del arreglo dinamico liberada con exito)" << std::endl;
}

void EjecutarSeccion2() {
    std::cout << "\n--- Parte 2 y 3: Lista Ligada ---\n";
    LinkedList miLista;

    // Agregar varios elementos aleatorios
    std::cout << "Agregando 5 elementos aleatorios a la lista..." << std::endl;
    for (int i = 0; i < 5; i++) {
        miLista.Add(std::rand() % 100);
    }

    std::cout << "\nLista generada:" << std::endl;
    miLista.Print();

    // Demostrar el SelectionSort en la lista
    std::cout << "\nOrdenando la lista con SelectionSort..." << std::endl;
    miLista.SelectionSort();
    miLista.Print();

    // Solicitar al usuario un índice para probar GetAt()
    int indiceUsuario;
    std::cout << "\nIngresa un indice para buscar con GetAt(): ";
    std::cin >> indiceUsuario;

    int valor = miLista.GetAt(indiceUsuario);
    if (valor != -1) {
        std::cout << "El valor en el indice " << indiceUsuario << " es: " << valor << std::endl;
    }

    // Al finalizar la función, 'miLista' sale de ámbito y se llama a su destructor automáticamente.
    std::cout << "(El destructor de ListaLigada se ejecutara al volver al menu, liberando todos los Nodos)" << std::endl;
}

// FUNCIÓN PRINCIPAL Y MENÚ
int main() {
    std::srand(static_cast<unsigned>(std::time(0))); // Semilla para valores aleatorios
    int opcion = 0;

    while (opcion != 3) {
        std::cout << "\n=========================================" << std::endl;
        std::cout << "   ESTRUCTURAS DE DATOS - PRACTICA 02" << std::endl;
        std::cout << "=========================================" << std::endl;
        std::cout << "1.- Selection Sort" << std::endl;
        std::cout << "2.- Lista Ligada" << std::endl;
        std::cout << "3.- Salir" << std::endl;
        std::cout << "Elige una opcion: ";
        std::cin >> opcion;

        switch (opcion) {
        case 1:
            EjecutarSeccion1();
            break;
        case 2:
            EjecutarSeccion2();
            break;
        case 3:
            std::cout << "Saliendo del programa. ¡Hasta luego!" << std::endl;
            break;
        default:
            std::cout << "Opcion invalida. Intentalo de nuevo." << std::endl;
            break;
        }
    }

    return 0;
}