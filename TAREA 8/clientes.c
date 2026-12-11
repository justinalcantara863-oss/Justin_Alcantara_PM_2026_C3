#include "clientes.h"

#include <stdlib.h>
#include <string.h>

static int copiar_texto(char *destino, size_t capacidad, const char *origen) {
    size_t longitud;

    if (origen == NULL) {
        return 0;
    }

    longitud = strlen(origen);
    if (longitud == 0 || longitud >= capacidad) {
        return 0;
    }

    memcpy(destino, origen, longitud + 1);
    return 1;
}

void clientes_inicializar(ListaClientes *lista) {
    if (lista != NULL) {
        lista->primero = NULL;
    }
}

int clientes_agregar(ListaClientes *lista, int id, const char *nombre,
                     const char *telefono) {
    Cliente *nuevo;
    Cliente *actual;

    if (lista == NULL || id <= 0 || nombre == NULL || telefono == NULL ||
        nombre[0] == '\0' || telefono[0] == '\0' ||
        clientes_buscar(lista, id) != NULL) {
        return 0;
    }

    nuevo = (Cliente *)malloc(sizeof *nuevo);
    if (nuevo == NULL) {
        return 0;
    }

    if (!copiar_texto(nuevo->nombre, sizeof nuevo->nombre, nombre) ||
        !copiar_texto(nuevo->telefono, sizeof nuevo->telefono, telefono)) {
        free(nuevo);
        return 0;
    }

    nuevo->id = id;
    nuevo->siguiente = NULL;

    if (lista->primero == NULL) {
        lista->primero = nuevo;
    } else {
        actual = lista->primero;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }

    return 1;
}

Cliente *clientes_buscar(ListaClientes *lista, int id) {
    Cliente *actual;

    if (lista == NULL || id <= 0) {
        return NULL;
    }

    actual = lista->primero;
    while (actual != NULL) {
        if (actual->id == id) {
            return actual;
        }
        actual = actual->siguiente;
    }

    return NULL;
}

int clientes_borrar(ListaClientes *lista, int id) {
    Cliente *actual;
    Cliente *anterior = NULL;

    if (lista == NULL || id <= 0) {
        return 0;
    }

    actual = lista->primero;
    while (actual != NULL && actual->id != id) {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        lista->primero = actual->siguiente;
    } else {
        anterior->siguiente = actual->siguiente;
    }

    free(actual);
    return 1;
}

int clientes_cantidad(const ListaClientes *lista) {
    const Cliente *actual;
    int cantidad = 0;

    if (lista == NULL) {
        return 0;
    }

    actual = lista->primero;
    while (actual != NULL) {
        ++cantidad;
        actual = actual->siguiente;
    }

    return cantidad;
}

void clientes_liberar(ListaClientes *lista) {
    Cliente *actual;

    if (lista == NULL) {
        return;
    }

    actual = lista->primero;
    while (actual != NULL) {
        Cliente *siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }

    lista->primero = NULL;
}
