#ifndef UTILIDADES_H
#define UTILIDADES_H

#include "Disco.h"
#include <string>
#include <vector>

// Estructura para almacenar información de columnas
struct Column {
    std::string name;
    std::string type;
    int size=0;
};

// Funciones para operar con el disco
std::vector<Column> leerEstructuraTabla(const std::string& archivo);
void cargarDesdeCSV(Disco& disco, const std::string& archivo_csv, const std::vector<Column>& columnas);
int calcularTamanoRegistro(const std::vector<Column>& columnas);
void buscarRegistro(Disco& disco, int index);
void buscarPorValor(const Disco& disco, const std::string& valor); // Nueva función
void insertarRegistro(Disco& disco, const std::vector<std::string>& registro, const std::vector<Column>& columnas);
void mostrarUbicacionRegistro(const Disco& disco, int index);
void mostrarEstructuraDisco(const Disco& disco);

#endif // UTILIDADES_H
