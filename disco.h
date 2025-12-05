#ifndef DISCO_H
#define DISCO_H

#include <vector>
#include <string>

class Sector {
public:
    int id;
    std::vector<char> data;      // Contenido binario del sector
    bool ocupado = false;        // Indica si el sector est� ocupado
    int siguienteParte = -1;     // Indica el ID del sector con la continuaci�n (-1 si no hay)

    Sector(int id, int tamanio);
};

class Pista {
public:
    int id;
    std::vector<Sector> sectors;

    Pista(int id, int num_sectors, int tamanio_sector);
};

class Superficie {
public:
    int id;
    std::vector<Pista> pistas;

    Superficie(int id, int num_pistas, int num_sectors, int tamanio_sector);
};

class Plato {
public:
    int id;
    std::vector<Superficie> superficies;

    Plato(int id, int num_pistas, int num_sectors, int tamanio_sector);
};

class Bloque {
public:
    int id;
    std::vector<Sector*> sectores;
    int max_sectores=2; // Máximo de sectores que puede contener
    bool ocupado;

    Bloque(int id, int max_sectores);
    void agregarSector(Sector* sector);
    bool estaLleno() const ;
    void mostrarContenido() const ;
};

class Disco {
public:
    int num_platos, num_pistas, num_sectors, tamanio_sector;
    int num_superficies = 2;
    std::vector<Plato> platos;
    std::vector<Bloque> bloques; // Nuevo miembro para manejar bloques

    Disco(int num_platos, int num_pistas, int num_sectors, int tamanio_sector);
};

#endif // DISCO_H