#include "utilidades.h"
#include "disco.cpp"
#include "utilidades.cpp"
#include "disco.h"
#include <iostream>

int main() {
    std::cout << "Iniciando el programa..." << std::endl;

    // Leer la estructura de la tabla
    std::vector<Column> columnas = leerEstructuraTabla("c:\\Users\\Alessandro\\Desktop\\.vscode\\struct_table (2).txt");
    
    // Inicializar disco
    Disco disco(10, 2, 1, 128);  // 2 platos, 3 pistas, 4 sectores por pista, 32 bytes por sector
    std::cout << "Disco creado con éxito." << std::endl;

    // Cargar datos desde un archivo CSV
    std::string archivo_csv = "Inventory.csv";  
    cargarDesdeCSV(disco, archivo_csv, columnas);
    std::cout << "Datos cargados desde el archivo." << std::endl;

    // Menú de operaciones
    int opcion;
    do {
        std::cout << "\n===== Menú de Opciones =====\n";
        std::cout << "1. Mostrar estructura del disco\n";
        std::cout << "2. Buscar registro por índice\n";
        std::cout << "3. Buscar registro por valor\n";
        std::cout << "4. Salir\n";
        std::cout << "Ingrese una opción: ";
        std::cin >> opcion;

        switch (opcion) {
            case 1: {
                // Mostrar estructura del disco
                mostrarEstructuraDisco(disco);
                break;
            }
            case 2: {
                // Solicitar índice al usuario y buscar el registro
                int index;
                std::cout << "Ingrese el índice del registro a buscar: ";
                std::cin >> index;
                //buscarRegistro(disco, index);
                mostrarUbicacionRegistro(disco, index);
                break;
            }
            case 3: {
                // Solicitar valor al usuario y buscar registros por valor
                std::string valor;
                std::cout << "Ingrese el valor a buscar: ";
                std::cin.ignore(); // Limpia el buffer de entrada
                std::getline(std::cin, valor);
                buscarPorValor(disco, valor);
                break;
            }
            case 4:
                std::cout << "Saliendo del programa...\n";
                break;
            default:
                std::cout << "Opción no válida. Intente de nuevo.\n";
        }
    } while (opcion != 4);

    return 0;
}