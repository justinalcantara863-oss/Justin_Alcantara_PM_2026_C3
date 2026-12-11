#ifndef DATOS_JSON_H
#define DATOS_JSON_H

#include "clientes.h"
#include "prestamos.h"
#include "vehiculos.h"

/* Guarda el sistema en el esquema JSON que define este proyecto. */
int datos_json_guardar(const char *ruta, const ListaClientes *clientes,
                       const ListaVehiculos *vehiculos,
                       const ListaPrestamos *prestamos);

/* Carga de forma segura: si el archivo es inválido, conserva las listas actuales. */
int datos_json_cargar(const char *ruta, ListaClientes *clientes,
                      ListaVehiculos *vehiculos, ListaPrestamos *prestamos);

#endif
