#ifndef ENTRADA_H
#define ENTRADA_H

#include <iostream>
#include <limits>
#include <string>

// Funciones reutilizables para leer datos de consola con validación.
namespace entrada {

inline std::string leerLinea(const std::string& msg) {
    std::string s;
    do {
        std::cout << msg;
        if (!std::getline(std::cin, s)) return "";
    } while (s.empty());
    return s;
}

inline int leerEntero(const std::string& msg, int min = 0,
                      int max = std::numeric_limits<int>::max()) {
    while (true) {
        std::string s = leerLinea(msg);
        if (s.empty() && !std::cin) return min;
        try {
            size_t pos;
            int v = std::stoi(s, &pos);
            if (pos == s.size() && v >= min && v <= max) return v;
        } catch (...) {}
        std::cout << "  Valor inválido. Intenta de nuevo.\n";
        if (!std::cin) return min;
    }
}

inline double leerDecimal(const std::string& msg) {
    while (true) {
        std::string s = leerLinea(msg);
        if (s.empty() && !std::cin) return 0;
        try {
            size_t pos;
            double v = std::stod(s, &pos);
            if (pos == s.size() && v >= 0) return v;
        } catch (...) {}
        std::cout << "  Valor inválido. Intenta de nuevo.\n";
        if (!std::cin) return 0;
    }
}

}  // namespace entrada

#endif
