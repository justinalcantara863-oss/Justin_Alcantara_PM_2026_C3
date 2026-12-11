#include "prestamos.h"

#include <inttypes.h>
#include <stdlib.h>

#define CUOTAS_MAXIMAS 600
#define ANIO_MINIMO 1886
#define ANIO_MAXIMO 9999

static void pagos_liberar(PagoMensual *pago) {
    while (pago != NULL) {
        PagoMensual *siguiente = pago->siguiente;
        free(pago);
        pago = siguiente;
    }
}

static void prestamo_liberar(Prestamo *prestamo) {
    if (prestamo != NULL) {
        pagos_liberar(prestamo->pagos);
        free(prestamo);
    }
}

void prestamos_inicializar(ListaPrestamos *lista) {
    if (lista != NULL) {
        lista->primero = NULL;
    }
}

int prestamos_agregar(ListaPrestamos *lista, int id, int idCliente,
                      int idVehiculo, int64_t montoCentavos,
                      int numeroCuotas, int primerMes, int primerAnio) {
    Prestamo *nuevo;
    Prestamo *ultimo;
    PagoMensual *ultimoPago = NULL;
    int64_t cuotaBase;
    int64_t sobrante;
    int mes = primerMes;
    int anio = primerAnio;

    if (lista == NULL || id <= 0 || idCliente <= 0 || idVehiculo <= 0 ||
        montoCentavos <= 0 || numeroCuotas <= 0 ||
        numeroCuotas > CUOTAS_MAXIMAS || primerMes < 1 || primerMes > 12 ||
        primerAnio < ANIO_MINIMO || primerAnio > ANIO_MAXIMO ||
        prestamos_buscar(lista, id) != NULL) {
        return 0;
    }

    nuevo = (Prestamo *)malloc(sizeof *nuevo);
    if (nuevo == NULL) {
        return 0;
    }

    nuevo->id = id;
    nuevo->idCliente = idCliente;
    nuevo->idVehiculo = idVehiculo;
    nuevo->montoFinanciadoCentavos = montoCentavos;
    nuevo->saldoCentavos = montoCentavos;
    nuevo->numeroCuotas = numeroCuotas;
    nuevo->pagos = NULL;
    nuevo->siguiente = NULL;

    cuotaBase = montoCentavos / numeroCuotas;
    sobrante = montoCentavos % numeroCuotas;

    for (int i = 1; i <= numeroCuotas; ++i) {
        PagoMensual *pago = (PagoMensual *)malloc(sizeof *pago);
        if (pago == NULL) {
            prestamo_liberar(nuevo);
            return 0;
        }

        pago->numero = i;
        pago->mes = mes;
        pago->anio = anio;
        pago->montoCuotaCentavos = cuotaBase + (i <= sobrante ? 1 : 0);
        pago->montoPagadoCentavos = 0;
        pago->siguiente = NULL;

        if (nuevo->pagos == NULL) {
            nuevo->pagos = pago;
        } else {
            ultimoPago->siguiente = pago;
        }
        ultimoPago = pago;

        ++mes;
        if (mes > 12) {
            mes = 1;
            ++anio;
        }
    }

    if (lista->primero == NULL) {
        lista->primero = nuevo;
    } else {
        ultimo = lista->primero;
        while (ultimo->siguiente != NULL) {
            ultimo = ultimo->siguiente;
        }
        ultimo->siguiente = nuevo;
    }

    return 1;
}

Prestamo *prestamos_buscar(ListaPrestamos *lista, int id) {
    Prestamo *actual;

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

int prestamos_registrar_abono(ListaPrestamos *lista, int idPrestamo,
                              int numeroCuota, int64_t montoAbonoCentavos) {
    Prestamo *prestamo = prestamos_buscar(lista, idPrestamo);
    PagoMensual *pago;

    if (prestamo == NULL || numeroCuota <= 0 || montoAbonoCentavos <= 0) {
        return 0;
    }

    pago = prestamo->pagos;
    while (pago != NULL && pago->numero != numeroCuota) {
        pago = pago->siguiente;
    }

    if (pago == NULL ||
        montoAbonoCentavos > pago->montoCuotaCentavos -
                                 pago->montoPagadoCentavos) {
        return 0;
    }

    pago->montoPagadoCentavos += montoAbonoCentavos;
    prestamo->saldoCentavos -= montoAbonoCentavos;
    return 1;
}

int prestamos_borrar(ListaPrestamos *lista, int id) {
    Prestamo *actual;
    Prestamo *anterior = NULL;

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

    prestamo_liberar(actual);
    return 1;
}

int prestamos_cantidad(const ListaPrestamos *lista) {
    const Prestamo *actual;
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

static void imprimir_monto(FILE *salida, int64_t centavos) {
    fprintf(salida, "%" PRId64 ".%02" PRId64, centavos / 100,
            centavos % 100);
}

int prestamos_reporte(const ListaPrestamos *lista, FILE *salida) {
    static const char *nombresMeses[] = {
        "enero", "febrero", "marzo", "abril", "mayo", "junio",
        "julio", "agosto", "septiembre", "octubre", "noviembre",
        "diciembre"};
    const Prestamo *prestamo;

    if (lista == NULL || salida == NULL) {
        return 0;
    }

    prestamo = lista->primero;
    if (prestamo == NULL) {
        return fputs("No hay prestamos registrados.\n", salida) != EOF;
    }
    while (prestamo != NULL) {
        const PagoMensual *pago = prestamo->pagos;

        if (fprintf(salida, "Prestamo %d (cliente %d, vehiculo %d)\n",
                    prestamo->id, prestamo->idCliente,
                    prestamo->idVehiculo) < 0) {
            return 0;
        }

        while (pago != NULL) {
            if (fprintf(salida, "%02d/%04d (%s): ", pago->mes, pago->anio,
                        nombresMeses[pago->mes - 1]) < 0) {
                return 0;
            }
            imprimir_monto(salida, pago->montoPagadoCentavos);
            if (fprintf(salida, " pagado de ") < 0) {
                return 0;
            }
            imprimir_monto(salida, pago->montoCuotaCentavos);
            if (fprintf(salida, " - %s\n",
                        pago->montoPagadoCentavos == pago->montoCuotaCentavos
                            ? "PAGADO"
                            : "NO PAGADO") < 0) {
                return 0;
            }
            pago = pago->siguiente;
        }

        if (fprintf(salida, "Saldo pendiente: ") < 0) {
            return 0;
        }
        imprimir_monto(salida, prestamo->saldoCentavos);
        if (fprintf(salida, "\n\n") < 0) {
            return 0;
        }

        prestamo = prestamo->siguiente;
    }

    return ferror(salida) == 0;
}

void prestamos_liberar(ListaPrestamos *lista) {
    Prestamo *actual;

    if (lista == NULL) {
        return;
    }

    actual = lista->primero;
    while (actual != NULL) {
        Prestamo *siguiente = actual->siguiente;
        prestamo_liberar(actual);
        actual = siguiente;
    }

    lista->primero = NULL;
}
