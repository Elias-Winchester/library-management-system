#include "Biblioteca.h"

#include <algorithm>
#include <cctype>
#include <fstream>

namespace {
std::string minusculas(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}
}  // namespace

Biblioteca::Biblioteca(std::string archivo) : archivo_(std::move(archivo)) {}

void Biblioteca::reconstruirIndice() {
    indice_.clear();
    for (size_t i = 0; i < libros_.size(); ++i) indice_[libros_[i].codigo()] = i;
}

bool Biblioteca::cargar() {
    libros_.clear();
    std::ifstream in(archivo_);
    if (in) {
        std::string linea;
        while (std::getline(in, linea)) {
            if (linea.empty()) continue;
            Libro l;
            if (Libro::deserializar(linea, l) && !indice_.count(l.codigo())) {
                indice_[l.codigo()] = libros_.size();
                libros_.push_back(l);
            }
        }
    }
    reconstruirIndice();
    return true;
}

bool Biblioteca::guardar() const {
    std::ofstream out(archivo_, std::ios::trunc);
    if (!out) return false;
    for (const auto& l : libros_) out << l.serializar() << '\n';
    return static_cast<bool>(out);
}

bool Biblioteca::agregar(const Libro& l) {
    if (indice_.count(l.codigo())) return false;
    indice_[l.codigo()] = libros_.size();
    libros_.push_back(l);
    return true;
}

Libro* Biblioteca::buscarPorCodigo(int codigo) {
    auto it = indice_.find(codigo);
    return it == indice_.end() ? nullptr : &libros_[it->second];
}

bool Biblioteca::eliminar(int codigo) {
    auto it = indice_.find(codigo);
    if (it == indice_.end()) return false;
    libros_.erase(libros_.begin() + static_cast<long>(it->second));
    reconstruirIndice();
    return true;
}

std::vector<const Libro*> Biblioteca::buscarPorTexto(const std::string& texto) const {
    std::vector<const Libro*> res;
    std::string q = minusculas(texto);
    for (const auto& l : libros_) {
        if (minusculas(l.titulo()).find(q) != std::string::npos ||
            minusculas(l.autor()).find(q) != std::string::npos)
            res.push_back(&l);
    }
    return res;
}
