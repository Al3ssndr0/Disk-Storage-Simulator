#include "./utilidades.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <regex>
#include "disco.h"

int calcularTamanoRegistro(const std::vector<Column>& columnas) {
    int tamano_total = 0;

    for (const auto& col : columnas) {
        if (col.type == "INTEGER") {
            tamano_total += sizeof(int); // Tamaño de un entero
        } 
        else if (col.type == "VARCHAR") {
            tamano_total += col.size; // Tamaño definido para VARCHAR
        } 
        else if (col.type == "DECIMAL") {
            tamano_total += sizeof(double); // Asumiendo que DECIMAL se almacena como double
        }
        // Agregar más tipos según sea necesario
    }

    return tamano_total; // Retornar el tamaño total calculado
}

std::vector<Column> leerEstructuraTabla(const std::string& archivo) {
    std::ifstream file(archivo);
    std::vector<Column> columnas;
    std::string linea;

    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo: " << archivo << std::endl;
        return columnas; // Retornar vacío si no se puede abrir
    } else {
        std::cout << "Archivo abierto correctamente." << std::endl;
    }

    while (std::getline(file, linea)) {
        // Ignorar líneas que no contienen definiciones de columnas
        if (linea.find("CREATE TABLE") != std::string::npos || linea.find(");") != std::string::npos) {
            continue;
        }

        std::regex regex(R"(\s*(\w+)\s+(\w+)(?:\s*\((\d+)(?:,\s*(\d+))?\))?\s*(NOT NULL|PRIMARY KEY)?;?)");
        std::smatch match;

        if (std::regex_search(linea, match, regex)) {
            Column col;
            col.name = match[1];
            col.type = match[2];

            try {
                col.size = std::stoi(match[3]); // Intenta convertir a entero
            } catch (const std::invalid_argument& e) {
                std::cerr << "Error: tamaño de columna no válido en la línea: " << linea << std::endl;
                continue; // Salta a la siguiente línea
            }
            columnas.push_back(col);
        }
    }

    file.close();
    return columnas;
}

void insertarRegistro(Disco& disco, const std::vector<std::string>& registro, const std::vector<Column>& columnas) {
    std::cout << "Insertando registro: " << registro[0] << ", " << registro[1] << std::endl;

    // Calcular el tamaño total del registro basado en la estructura de la tabla
    int tamanoRegistro = calcularTamanoRegistro(columnas);
    std::vector<char> buffer(tamanoRegistro); // Reservar espacio para el registro

    // Empaquetar datos en formato binario
    /* std::vector<char> buffer;*/
    for (const auto& campo : registro) {
        buffer.insert(buffer.end(), campo.begin(), campo.end());
        buffer.push_back('\0'); // Separador de campos
    }

    std::cout << "Tamaño total del registro: " << buffer.size() << std::endl;

    // Insertar datos en sectores
    int current_sector = -1;
    while (!buffer.empty()) {
        bool sector_asignado = false;

        for (auto& plato : disco.platos) {
            for (auto& superficie : plato.superficies) {
                for (auto& pista : superficie.pistas) {
                    for (auto& sector : pista.sectors) {
                        if (!sector.ocupado) {
                            // Copiar datos al sector
                            int copy_size = std::min(disco.tamanio_sector, static_cast<int>(buffer.size()));
                            std::copy(buffer.begin(), buffer.begin() + copy_size, sector.data.begin());
                            sector.ocupado = true;

                            // Actualizar buffer
                            buffer.erase(buffer.begin(), buffer.begin() + copy_size);

                            // Enlazar sectores si es necesario
                            if (current_sector != -1) {
                                pista.sectors[current_sector].siguienteParte = sector.id;
                            }
                            current_sector = sector.id;

                            sector_asignado = true;
                            break;
                        }
                    }
                    if (sector_asignado) break;
                }
                if (sector_asignado) break;
            }
            if (sector_asignado) break;
        }

        // Si no encontramos sectores libres
        if (!sector_asignado) {
            std::cerr << "Error: No hay sectores libres suficientes para este registro." << std::endl;
            return;
        }
    }

    std::cout << "Registro insertado correctamente." << std::endl;
}


void cargarDesdeCSV(Disco& disco, const std::string& archivo_csv, const std::vector<Column>& columnas) {
    std::ifstream file(archivo_csv);
    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo: " << archivo_csv << "\n";
        return;
    }

    std::string linea;
    bool esPrimeraLinea = true; // Ignorar encabezados
    while (std::getline(file, linea)) {
        if (esPrimeraLinea) {
            esPrimeraLinea = false;
            continue;
        }

        std::istringstream stream(linea);
        std::string celda;
        std::vector<std::string> registro;

        while (std::getline(stream, celda, ',')) {
            registro.push_back(celda);
        }

        if (!registro.empty()) {
            insertarRegistro(disco, registro, columnas);
        }
    }

    file.close();
    std::cout << "Datos cargados desde el archivo: " << archivo_csv << "\n";
}

/*
void buscarRegistro(const Disco& disco, int index) {
    std::cout << "Buscando registro con índice: " << index << "\n";

    // Recorrer todos los bloques del disco
    for (const auto& bloque : disco.bloques) {
        // Reconstruir los datos del bloque
        std::vector<char> datos = bloque.mostrarContenido();

        // Leer el índice del registro
        int registroIndex;
        std::memcpy(&registroIndex, datos.data(), sizeof(int)); // Leer los primeros 4 bytes como el índice

        // Verificar si coincide con el índice solicitado
        if (registroIndex == index) {
            std::cout << "Registro encontrado en el bloque " << bloque.id << ":\n";

            // Mostrar las ubicaciones de los sectores
            for (const auto& sector : bloque.sectores) {
                std::cout << "  Sector: " << sector->id << "\n";
            }

            // Mostrar el contenido completo del registro
            std::string contenido(datos.begin(), datos.end());
            std::cout << "Contenido: " << contenido << "\n";

            return;
        }
    }

  
    std::cout << "No se encontró ningún registro con el índice: " << index << "\n";
}
*/

void buscarRegistro(const Disco& disco, int index) {
    for (const auto& plato : disco.platos) {
        for (const auto& superficie : plato.superficies) {
            for (const auto& pista : superficie.pistas) {
                for (const auto& sector : pista.sectors) {
                    if (sector.ocupado) {
                        int sector_index;
                        std::memcpy(&sector_index, sector.data.data(), sizeof(int));
                        if (sector_index == index) {
                            std::cout << "Registro encontrado en:\n";
                            std::cout << "  Plato: " << plato.id << "\n";
                            std::cout << "  Superficie: " << superficie.id << "\n";
                            std::cout << "  Pista: " << pista.id << "\n";
                            std::cout << "  Sector: " << sector.id << "\n";
                            return;
                        }
                    }
                }
            }
        }
    }
    std::cout << "Registro con índice " << index << " no encontrado.\n";
}

void mostrarUbicacionRegistro(const Disco& disco, int index) {
    bool registroEncontrado = false;

    // Recorrer bloques para buscar el registro
    for (const auto& bloque : disco.bloques) {
        // Verificar si el bloque tiene sectores
        if (!bloque.sectores.empty()) {
            // Recorrer los sectores del bloque
            for (const auto& sector : bloque.sectores) {
                // Leer el índice del registro desde el sector
                int registroIndex;
                std::memcpy(&registroIndex, sector->data.data(), sizeof(int)); // Leer los primeros 4 bytes como el índice

                // Si el índice coincide
                if (registroIndex == index) {
                    registroEncontrado = true;

                    // Mostrar información del bloque
                    std::cout << "Registro encontrado en el Bloque " << bloque.id << ": ";
                    std::cout << "  Sectores involucrados: ";

                    for (const auto& sec : bloque.sectores) {
                        std::cout << "    Plato: " << sec->id / (disco.num_superficies * disco.num_pistas * disco.num_sectors) << "\n";
                        std::cout << "    Superficie: " << (sec->id / (disco.num_pistas * disco.num_sectors)) % disco.num_superficies << "\n";
                        std::cout << "    Pista: " << (sec->id / disco.num_sectors) % disco.num_pistas << " - ";
                        std::cout << "    Sector: " << sec->id % disco.num_sectors << " - ";
                    }

                    // Mostrar contenido del registro reconstruido
                    std::cout << "Registro completo: ";
                    for (char c : sector->data) {
                        std::cout << c;
                    }
                    std::cout << "\n";

                    return; // Salir después de encontrar el registro
                }
            }
        }
    }

    // Si no se encontró el índice
    if (!registroEncontrado) {
        std::cout << "Registro con índice " << index << " no encontrado.\n";
    }
}

//nueva funcion: 
void buscarPorValor(const Disco& disco, const std::string& valorBuscado) {
    std::cout << "Buscando registros que contengan el valor: " << valorBuscado << " -/- ";

    bool encontrado = false;
    int bloque_id = 0;
    Bloque nuevoBloque(bloque_id++, 2); // Crear un nuevo bloque que puede contener 2 sectores

    // Recorrer todos los platos, superficies, pistas y sectores
    for (const auto& plato : disco.platos) {
        
        for (const auto& superficie : plato.superficies) {
         
            for (const auto& pista : superficie.pistas) {
            
                for (const auto& sector : pista.sectors) { // Cambiar a const auto&
                   
                    // Convertir el contenido del sector a string para buscar el valor
                    std::string datosComoString(sector.data.begin(), sector.data.end());

                    // Verificar si el valor está presente en los datos
                    if (datosComoString.find(valorBuscado) != std::string::npos) {
                        encontrado = true;
                        std::cout << "Valor encontrado - ";
                        std::cout<<"plato: "<<plato.id<<" superficie: "<<superficie.id<<" pista: "<<pista.id<<" sector: "<<sector.id<<std::endl;
                        nuevoBloque.mostrarContenido();
                        // Agregar el sector al bloque
                        if (nuevoBloque.estaLleno()) {
                            // Mostrar el bloque actual y crear uno nuevo
                            //nuevoBloque.mostrarContenido();
                            //std::string content = nuevoBloque.mostrarContenido();
                            //std::cout << content << " - ";

                            nuevoBloque = Bloque(bloque_id++, 2); // Crear un nuevo bloque
                        }
                        nuevoBloque.agregarSector(const_cast<Sector*>(&sector)); // Usar const_cast para eliminar const
                    }
                }
            }
        }
    }

    // Mostrar el último bloque si tiene sectores
    if (!nuevoBloque.sectores.empty()) {
        nuevoBloque.mostrarContenido();
        std::cout << " - ";
        
    }

    if (!encontrado) {
        std::cout << "No se encontraron registros con el valor: " << valorBuscado << " ";
    }
}

void mostrarEstructuraDisco(const Disco& disco) {
    std::cout << "Estructura del Disco: ";

    for (const auto& plato : disco.platos) {
        std::cout << "Plato " << plato.id << ":\n";

        for (const auto& superficie : plato.superficies) {
            std::cout << "  Superficie " << superficie.id << ":\n";

            for (const auto& pista : superficie.pistas) {
                int sectoresOcupados = 0, sectoresLibres = 0;

                for (const auto& sector : pista.sectors) {
                    if (sector.ocupado) {
                        ++sectoresOcupados;
                    } else {
                        ++sectoresLibres;
                    }
                }

                std::cout << "    Pista " << pista.id << ": "
                          << sectoresOcupados << " sectores ocupados, "
                          << sectoresLibres << " sectores libres -//- ";
            }
        }
    }
}
        