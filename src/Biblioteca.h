#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <string>
#include <unordered_map>
#include <vector>

#include "Libro.h"

// Catálogo de libros con CRUD, búsqueda rápida y persistencia en archivo.
// Un índice hash (código -> posición) hace la búsqueda por código O(1).
class Biblioteca {
public:
    explicit Biblioteca(std::string archivo);

    bool cargar();
    bool guardar() const;

    bool agregar(const Libro& l);            // false si el código ya existe
    Libro* buscarPorCodigo(int codigo);      // O(1), nullptr si no existe
    bool eliminar(int codigo);
    // Búsqueda sin distinguir mayúsculas por texto contenido en título o autor.
    std::vector<const Libro*> buscarPorTexto(const std::string& texto) const;
    const std::vector<Libro>& todos() const { return libros_; }

private:
    void reconstruirIndice();

    std::string archivo_;
    std::vector<Libro> libros_;
    std::unordered_map<int, size_t> indice_;
};

#endif
