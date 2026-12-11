#include "vehiculos.h"

#include <stdlib.h>
#include <string.h>

#define ANIO_MINIMO 1886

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

void vehiculos_inicializar(ListaVehiculos *lista) {
    if (lista != NULL) {
        lista->primero = NULL;
    }
}

int vehiculos_agregar(ListaVehiculos *lista, int id, const char *marca,
                      const char *modelo, int anio) {
    Vehiculo *nuevo;
    Vehiculo *actual;

    if (lista == NULL || id <= 0 || marca == NULL || modelo == NULL ||
        marca[0] == '\0' || modelo[0] == '\0' || anio < ANIO_MINIMO ||
        vehiculos_buscar(lista, id) != NULL) {
        return 0;
    }

    nuevo = (Vehiculo *)malloc(sizeof *nuevo);
    if (nuevo == NULL) {
        return 0;
    }

    if (!copiar_texto(nuevo->marca, sizeof nuevo->marca, marca) ||
        !copiar_texto(nuevo->modelo, sizeof nuevo->modelo, modelo)) {
        free(nuevo);
        return 0;
    }

    nuevo->id = id;
    nuevo->anio = anio;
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

Vehiculo *vehiculos_buscar(ListaVehiculos *lista, int id) {
    Vehiculo *actual;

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

int vehiculos_borrar(ListaVehiculos *lista, int id) {
    Vehiculo *actual;
    Vehiculo *anterior = NULL;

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

int vehiculos_cantidad(const ListaVehiculos *lista) {
    const Vehiculo *actual;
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

void vehiculos_liberar(ListaVehiculos *lista) {
    Vehiculo *actual;

    if (lista == NULL) {
        return;
    }

    actual = lista->primero;
    while (actual != NULL) {
        Vehiculo *siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }

    lista->primero = NULL;
}
