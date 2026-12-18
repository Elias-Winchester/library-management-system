# Library Management System

Aplicación de consola en **C++** para administrar el catálogo de una biblioteca. Programación orientada a objetos, CRUD completo, búsqueda rápida y persistencia en archivos de texto.

## Características

- Registro de libros: **código, título, autor, género, año y ejemplares**.
- **CRUD completo**: agregar, listar, buscar, editar y eliminar.
- **Búsqueda rápida**: por código en O(1) (índice hash) y por texto en título o autor (sin distinguir mayúsculas).
- Guardado automático en `data/libros.txt` (un libro por línea, campos separados por `|`).
- Código organizado en clases y funciones reutilizables.

## Estructura

```
src/
  Libro.h/.cpp        Clase Libro (datos + serialización)
  Biblioteca.h/.cpp   Catálogo: CRUD, índice de búsqueda y archivo
  Entrada.h           Funciones reutilizables de lectura validada
  main.cpp            Menú de consola
data/libros.txt       Datos de ejemplo
```

## Compilar y ejecutar

Requiere `g++` con soporte C++17.

```bash
make
./biblioteca              # usa data/libros.txt
./biblioteca otro.txt     # usa otro archivo de datos
```
