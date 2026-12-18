#ifndef LIBRO_H
#define LIBRO_H

#include <string>

// Representa un libro del catálogo.
class Libro {
public:
    Libro() = default;
    Libro(int codigo, std::string titulo, std::string autor, std::string genero,
          int anio, int ejemplares);

    int codigo() const { return codigo_; }
    const std::string& titulo() const { return titulo_; }
    const std::string& autor() const { return autor_; }
    const std::string& genero() const { return genero_; }
    int anio() const { return anio_; }
    int ejemplares() const { return ejemplares_; }

    void setTitulo(const std::string& v) { titulo_ = v; }
    void setAutor(const std::string& v) { autor_ = v; }
    void setGenero(const std::string& v) { genero_ = v; }
    void setAnio(int v) { anio_ = v; }
    void setEjemplares(int v) { ejemplares_ = v; }

    std::string serializar() const;  // campos separados por '|'
    static bool deserializar(const std::string& linea, Libro& out);

private:
    int codigo_ = 0;
    std::string titulo_, autor_, genero_;
    int anio_ = 0;
    int ejemplares_ = 0;
};

#endif
