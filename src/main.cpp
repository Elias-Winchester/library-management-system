#include <iomanip>
#include <iostream>

#include "Biblioteca.h"
#include "Entrada.h"

using namespace std;

static void cabecera() {
    cout << left << setw(8) << "Código" << setw(32) << "Título" << setw(22) << "Autor"
         << setw(14) << "Género" << setw(6) << "Año" << "Ejemplares\n"
         << string(90, '-') << '\n';
}

static void imprimir(const Libro& l) {
    cout << left << setw(8) << l.codigo() << setw(32) << l.titulo().substr(0, 30)
         << setw(22) << l.autor().substr(0, 20) << setw(14) << l.genero() << setw(6)
         << l.anio() << l.ejemplares() << '\n';
}

static void agregar(Biblioteca& b) {
    int codigo = entrada::leerEntero("Código: ", 1);
    if (b.buscarPorCodigo(codigo)) {
        cout << "Ya existe un libro con ese código.\n";
        return;
    }
    string titulo = entrada::leerLinea("Título: ");
    string autor = entrada::leerLinea("Autor: ");
    string genero = entrada::leerLinea("Género: ");
    int anio = entrada::leerEntero("Año de publicación: ", 0, 2100);
    int ej = entrada::leerEntero("Ejemplares: ", 0);
    b.agregar(Libro(codigo, titulo, autor, genero, anio, ej));
    b.guardar();
    cout << "Libro agregado.\n";
}

static void listar(Biblioteca& b) {
    if (b.todos().empty()) {
        cout << "El catálogo está vacío.\n";
        return;
    }
    cabecera();
    for (const auto& l : b.todos()) imprimir(l);
}

static void buscarCodigo(Biblioteca& b) {
    Libro* l = b.buscarPorCodigo(entrada::leerEntero("Código a buscar: ", 1));
    if (!l) {
        cout << "No se encontró el libro.\n";
        return;
    }
    cabecera();
    imprimir(*l);
}

static void buscarTexto(Biblioteca& b) {
    auto res = b.buscarPorTexto(entrada::leerLinea("Texto en título o autor: "));
    if (res.empty()) {
        cout << "Sin resultados.\n";
        return;
    }
    cabecera();
    for (const Libro* l : res) imprimir(*l);
}

static void editar(Biblioteca& b) {
    Libro* l = b.buscarPorCodigo(entrada::leerEntero("Código a editar: ", 1));
    if (!l) {
        cout << "No se encontró el libro.\n";
        return;
    }
    cout << "Editando (el código no se puede cambiar). Nuevos datos:\n";
    l->setTitulo(entrada::leerLinea("Título: "));
    l->setAutor(entrada::leerLinea("Autor: "));
    l->setGenero(entrada::leerLinea("Género: "));
    l->setAnio(entrada::leerEntero("Año de publicación: ", 0, 2100));
    l->setEjemplares(entrada::leerEntero("Ejemplares: ", 0));
    b.guardar();
    cout << "Registro actualizado.\n";
}

static void eliminar(Biblioteca& b) {
    if (b.eliminar(entrada::leerEntero("Código a eliminar: ", 1))) {
        b.guardar();
        cout << "Libro eliminado.\n";
    } else {
        cout << "No se encontró el libro.\n";
    }
}

int main(int argc, char** argv) {
    string archivo = argc > 1 ? argv[1] : "data/libros.txt";
    Biblioteca biblioteca(archivo);
    biblioteca.cargar();

    int op;
    do {
        cout << "\n=== BIBLIOTECA ===\n"
                "1. Agregar libro\n2. Listar catálogo\n3. Buscar por código\n"
                "4. Buscar por título/autor\n5. Editar libro\n6. Eliminar libro\n0. Salir\n";
        op = entrada::leerEntero("Opción: ", 0, 6);
        switch (op) {
            case 1: agregar(biblioteca); break;
            case 2: listar(biblioteca); break;
            case 3: buscarCodigo(biblioteca); break;
            case 4: buscarTexto(biblioteca); break;
            case 5: editar(biblioteca); break;
            case 6: eliminar(biblioteca); break;
            default: break;
        }
    } while (op != 0 && cin);
    cout << "Hasta luego.\n";
    return 0;
}
