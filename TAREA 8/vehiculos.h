#ifndef VEHICULOS_H
#define VEHICULOS_H

#define VEHICULO_MARCA_MAX 59
#define VEHICULO_MODELO_MAX 59

typedef struct Vehiculo {
    int id;
    char marca[VEHICULO_MARCA_MAX + 1];
    char modelo[VEHICULO_MODELO_MAX + 1];
    int anio;
    struct Vehiculo *siguiente;
} Vehiculo;

typedef struct {
    Vehiculo *primero;
} ListaVehiculos;

void vehiculos_inicializar(ListaVehiculos *lista);
int vehiculos_agregar(ListaVehiculos *lista, int id, const char *marca,
                      const char *modelo, int anio);
Vehiculo *vehiculos_buscar(ListaVehiculos *lista, int id);
int vehiculos_borrar(ListaVehiculos *lista, int id);
int vehiculos_cantidad(const ListaVehiculos *lista);
void vehiculos_liberar(ListaVehiculos *lista);

#endif
