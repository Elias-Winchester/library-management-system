#include "Libro.h"

#include <sstream>
#include <vector>

Libro::Libro(int codigo, std::string titulo, std::string autor, std::string genero,
             int anio, int ejemplares)
    : codigo_(codigo), titulo_(std::move(titulo)), autor_(std::move(autor)),
      genero_(std::move(genero)), anio_(anio), ejemplares_(ejemplares) {}

std::string Libro::serializar() const {
    std::ostringstream os;
    os << codigo_ << '|' << titulo_ << '|' << autor_ << '|' << genero_ << '|' << anio_
       << '|' << ejemplares_;
    return os.str();
}

bool Libro::deserializar(const std::string& linea, Libro& out) {
    std::vector<std::string> c;
    std::stringstream ss(linea);
    std::string campo;
    while (std::getline(ss, campo, '|')) c.push_back(campo);
    if (c.size() != 6) return false;
    try {
        out = Libro(std::stoi(c[0]), c[1], c[2], c[3], std::stoi(c[4]), std::stoi(c[5]));
    } catch (...) {
        return false;
    }
    return true;
}
