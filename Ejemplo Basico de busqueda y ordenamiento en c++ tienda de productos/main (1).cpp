#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Producto {
    int codigo;
    string nombre;
    string categoria;
    double precio;
    int stock;
};

// Cargar productos desde productos.txt hacia un arreglo dinámico
int cargarDesdeArchivo(const string& nombreArchivo, Producto*& lista) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        return 0;
    }

    // Primero contamos cuántas líneas válidas hay
    string linea;
    int total = 0;
    while (getline(archivo, linea)) {
        if (!linea.empty()) total++;
    }

    if (total == 0) {
        archivo.close();
        return 0;
    }

    // Reservamos memoria dinámica exacta
    lista = new Producto[total];
    archivo.clear();
    archivo.seekg(0);

    int i = 0;
    while (getline(archivo, linea) && i < total) {
        if (linea.empty()) continue;

        size_t pos1 = linea.find('|');
        size_t pos2 = linea.find('|', pos1 + 1);
        size_t pos3 = linea.find('|', pos2 + 1);
        size_t pos4 = linea.find('|', pos3 + 1);

        lista[i].codigo = stoi(linea.substr(0, pos1));
        lista[i].nombre = linea.substr(pos1 + 1, pos2 - pos1 - 1);
        lista[i].categoria = linea.substr(pos2 + 1, pos3 - pos2 - 1);
        lista[i].precio = stod(linea.substr(pos3 + 1, pos4 - pos3 - 1));
        lista[i].stock = stoi(linea.substr(pos4 + 1));
        i++;
    }

    archivo.close();
    return total;
}

void mostrarLista(Producto* lista, int n) {
    cout << "\n=====================================================================\n";
    cout << left << setw(8) << "CODIGO"
         << setw(22) << "NOMBRE"
         << setw(15) << "CATEGORIA"
         << setw(12) << "PRECIO"
         << setw(8) << "STOCK" << "\n";
    cout << "=====================================================================\n";
    for (int i = 0; i < n; i++) {
        cout << left << setw(8) << lista[i].codigo
             << setw(22) << lista[i].nombre
             << setw(15) << lista[i].categoria
             << "S/ " << setw(9) << fixed << setprecision(2) << lista[i].precio
             << setw(8) << lista[i].stock << "\n";
    }
    cout << "=====================================================================\n";
}

// 1. ORDENAMIENTO BURBUJA (Bubble Sort) por precio ascendente
void ordenarPorPrecioBurbuja(Producto* lista, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (lista[j].precio > lista[j + 1].precio) {
                Producto temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }
}

// 2. ORDENAMIENTO POR SELECCION (Selection Sort) por codigo ascendente
void ordenarPorCodigoSeleccion(Producto* lista, int n) {
    for (int i = 0; i < n - 1; i++) {
        int indiceMin = i;
        for (int j = i + 1; j < n; j++) {
            if (lista[j].codigo < lista[indiceMin].codigo) {
                indiceMin = j;
            }
        }
        if (indiceMin != i) {
            Producto temp = lista[i];
            lista[i] = lista[indiceMin];
            lista[indiceMin] = temp;
        }
    }
}

// 3. BUSQUEDA LINEAL por nombre (coincidencia parcial o exacta)
int busquedaLinealPorNombre(Producto* lista, int n, const string& clave) {
    for (int i = 0; i < n; i++) {
        if (lista[i].nombre.find(clave) != string::npos) {
            return i; // Retorna la posición encontrada
        }
    }
    return -1; // No encontrado
}

// 4. BUSQUEDA BINARIA por codigo (requiere arreglo ordenado por codigo)
int busquedaBinariaPorCodigo(Producto* lista, int n, int codigoBuscado) {
    int izquierda = 0;
    int derecha = n - 1;

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;

        if (lista[medio].codigo == codigoBuscado) {
            return medio;
        }
        if (lista[medio].codigo < codigoBuscado) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }
    return -1;
}

int main() {
    const string ARCHIVO = "productos.txt";
    Producto* catalogo = nullptr;
    int n = cargarDesdeArchivo(ARCHIVO, catalogo);

    if (n == 0) {
        cout << "No se pudo cargar '" << ARCHIVO << "'. Ejecuta primero el programa de Archivos.\n";
        return 1;
    }

    int opcion;
    do {
        cout << "\n=== SISTEMA E-COMMERCE: BUSQUEDA Y ORDENAMIENTO ===\n";
        cout << "1. Mostrar catalogo actual\n";
        cout << "2. Ordenar productos por PRECIO (Metodo Burbuja)\n";
        cout << "3. Ordenar productos por CODIGO (Metodo Seleccion)\n";
        cout << "4. Buscar producto por NOMBRE (Busqueda Lineal)\n";
        cout << "5. Buscar producto por CODIGO (Busqueda Binaria)\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            mostrarLista(catalogo, n);
        } else if (opcion == 2) {
            ordenarPorPrecioBurbuja(catalogo, n);
            cout << "\nCatalogo ordenado por precio (menor a mayor):\n";
            mostrarLista(catalogo, n);
        } else if (opcion == 3) {
            ordenarPorCodigoSeleccion(catalogo, n);
            cout << "\nCatalogo ordenado por codigo (ascendente):\n";
            mostrarLista(catalogo, n);
        } else if (opcion == 4) {
            cin.ignore();
            string nombreBuscado;
            cout << "Ingrese nombre o palabra clave del producto: ";
            getline(cin, nombreBuscado);

            int pos = busquedaLinealPorNombre(catalogo, n, nombreBuscado);
            if (pos != -1) {
                cout << "\nProducto encontrado en la posicion [" << pos << "]:\n";
                cout << "Codigo: " << catalogo[pos].codigo
                     << " | Nombre: " << catalogo[pos].nombre
                     << " | Precio: S/ " << catalogo[pos].precio
                     << " | Stock: " << catalogo[pos].stock << "\n";
            } else {
                cout << "\nNo se encontro ningun producto con ese nombre.\n";
            }
        } else if (opcion == 5) {
            // Garantizamos orden por código antes de aplicar búsqueda binaria
            ordenarPorCodigoSeleccion(catalogo, n);
            int cod;
            cout << "Ingrese el codigo exacto del producto: ";
            cin >> cod;

            int pos = busquedaBinariaPorCodigo(catalogo, n, cod);
            if (pos != -1) {
                cout << "\nProducto encontrado mediante Busqueda Binaria en posicion [" << pos << "]:\n";
                cout << "Codigo: " << catalogo[pos].codigo
                     << " | Nombre: " << catalogo[pos].nombre
                     << " | Precio: S/ " << catalogo[pos].precio
                     << " | Stock: " << catalogo[pos].stock << "\n";
            } else {
                cout << "\nCodigo no registrado en el catalogo.\n";
            }
        }
    } while (opcion != 0);

    delete[] catalogo; // Liberar memoria dinámica
    return 0;
}