#include "../vehiculos.h"

#include <assert.h>
#include <string.h>

int main(void) {
    ListaVehiculos lista;
    Vehiculo *vehiculo;

    vehiculos_inicializar(&lista);
    assert(vehiculos_cantidad(&lista) == 0);

    assert(vehiculos_agregar(&lista, 10, "Toyota", "Corolla", 2020));
    assert(vehiculos_agregar(&lista, 11, "Honda", "Civic", 2022));
    assert(vehiculos_cantidad(&lista) == 2);

    vehiculo = vehiculos_buscar(&lista, 10);
    assert(vehiculo != NULL);
    assert(strcmp(vehiculo->marca, "Toyota") == 0);
    assert(strcmp(vehiculo->modelo, "Corolla") == 0);
    assert(vehiculo->anio == 2020);

    assert(!vehiculos_agregar(&lista, 10, "Otra", "Marca", 2021));
    assert(!vehiculos_agregar(&lista, 12, "", "Modelo", 2021));
    assert(!vehiculos_agregar(&lista, 12, "Marca", "Modelo", 1800));
    assert(vehiculos_buscar(&lista, 99) == NULL);

    assert(vehiculos_borrar(&lista, 10));
    assert(vehiculos_buscar(&lista, 10) == NULL);
    assert(vehiculos_cantidad(&lista) == 1);
    assert(!vehiculos_borrar(&lista, 10));
    assert(vehiculos_borrar(&lista, 11));
    assert(lista.primero == NULL);

    assert(vehiculos_agregar(&lista, 12, "Kia", "Rio", 2023));
    vehiculos_liberar(&lista);
    assert(lista.primero == NULL);
    assert(vehiculos_cantidad(&lista) == 0);

    return 0;
}
