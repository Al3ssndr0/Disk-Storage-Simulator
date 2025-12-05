#include "disco.h"
#include <iostream>

Sector::Sector(int id, int tamanio) : id(id), data(tamanio, 0) {}

Pista::Pista(int id, int num_sectors, int tamanio_sector) : id(id) {
    for (int i = 0; i < num_sectors; ++i) {
        sectors.emplace_back(i, tamanio_sector);
    }
}

Superficie::Superficie(int id, int num_pistas, int num_sectors, int tamanio_sector) : id(id) {
    for (int i = 0; i < num_pistas; ++i) {
        pistas.emplace_back(i, num_sectors, tamanio_sector);
    }
}

Plato::Plato(int id, int num_pistas, int num_sectors, int tamanio_sector) : id(id) {
    for (int i = 0; i < 2; ++i) {  // Cada plato tiene 2 superficies
        superficies.emplace_back(i, num_pistas, num_sectors, tamanio_sector);
    }
}

Bloque::Bloque(int id, int max_sectores) : id(id), max_sectores(max_sectores), ocupado(false){}

void Bloque::agregarSector(Sector* sector) {
    sectores.push_back(sector);
    ocupado = true;
}

bool Bloque::estaLleno() const {
        return sectores.size() >= max_sectores;
}

void Bloque::mostrarContenido() const {
    std::cout << "Bloque " << id << ":\n";
    for (const auto& sector : sectores) {
        std::cout << "  Sector " << sector->id << ": ";
        std::string contenido(sector->data.begin(), sector->data.end());
        std::cout << contenido << "\n"; // Mostrar contenido del sector
    }
}

Disco::Disco(int num_platos, int num_pistas, int num_sectors, int tamanio_sector)
    : num_platos(num_platos), num_pistas(num_pistas), num_sectors(num_sectors), tamanio_sector(tamanio_sector) {
    for (int i = 0; i < num_platos; ++i) {
        platos.emplace_back(i, num_pistas, num_sectors, tamanio_sector);
 
    }
}
