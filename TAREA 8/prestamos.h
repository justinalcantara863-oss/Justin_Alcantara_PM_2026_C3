#ifndef PRESTAMOS_H
#define PRESTAMOS_H

#include <stdint.h>
#include <stdio.h>

typedef struct PagoMensual {
    int numero;
    int mes;
    int anio;
    int64_t montoCuotaCentavos;
    int64_t montoPagadoCentavos;
    struct PagoMensual *siguiente;
} PagoMensual;

typedef struct Prestamo {
    int id;
    int idCliente;
    int idVehiculo;
    int64_t montoFinanciadoCentavos;
    int64_t saldoCentavos;
    int numeroCuotas;
    PagoMensual *pagos;
    struct Prestamo *siguiente;
} Prestamo;

typedef struct {
    Prestamo *primero;
} ListaPrestamos;

void prestamos_inicializar(ListaPrestamos *lista);
int prestamos_agregar(ListaPrestamos *lista, int id, int idCliente,
                      int idVehiculo, int64_t montoCentavos,
                      int numeroCuotas, int primerMes, int primerAnio);
Prestamo *prestamos_buscar(ListaPrestamos *lista, int id);
int prestamos_registrar_abono(ListaPrestamos *lista, int idPrestamo,
                              int numeroCuota, int64_t montoAbonoCentavos);
int prestamos_borrar(ListaPrestamos *lista, int id);
int prestamos_cantidad(const ListaPrestamos *lista);
int prestamos_reporte(const ListaPrestamos *lista, FILE *salida);
void prestamos_liberar(ListaPrestamos *lista);

#endif
