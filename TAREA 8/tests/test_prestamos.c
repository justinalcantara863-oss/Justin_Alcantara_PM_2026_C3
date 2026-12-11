#include "../prestamos.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    ListaPrestamos lista;
    Prestamo *prestamo;
    char reporte[1024];
    size_t bytesLeidos;
    FILE *temporal;

    prestamos_inicializar(&lista);
    assert(prestamos_cantidad(&lista) == 0);
    assert(prestamos_agregar(&lista, 100, 1, 10, 100001, 3, 11, 2026));
    assert(prestamos_cantidad(&lista) == 1);

    prestamo = prestamos_buscar(&lista, 100);
    assert(prestamo != NULL);
    assert(prestamo->montoFinanciadoCentavos == 100001);
    assert(prestamo->saldoCentavos == 100001);
    assert(prestamo->pagos->montoCuotaCentavos == 33334);
    assert(prestamo->pagos->siguiente->montoCuotaCentavos == 33334);
    assert(prestamo->pagos->siguiente->siguiente->montoCuotaCentavos == 33333);
    assert(prestamo->pagos->mes == 11 && prestamo->pagos->anio == 2026);
    assert(prestamo->pagos->siguiente->siguiente->mes == 1);
    assert(prestamo->pagos->siguiente->siguiente->anio == 2027);

    assert(!prestamos_agregar(&lista, 100, 1, 10, 50000, 2, 1, 2027));
    assert(!prestamos_agregar(&lista, 101, 1, 10, 0, 2, 1, 2027));
    assert(!prestamos_agregar(&lista, 101, 1, 10, 50000, 0, 1, 2027));

    assert(!prestamos_registrar_abono(&lista, 100, 1, 0));
    assert(!prestamos_registrar_abono(&lista, 100, 4, 100));
    assert(prestamos_registrar_abono(&lista, 100, 1, 10000));
    assert(prestamo->pagos->montoPagadoCentavos == 10000);
    assert(prestamo->saldoCentavos == 90001);
    assert(!prestamos_registrar_abono(&lista, 100, 1, 23335));
    assert(prestamos_registrar_abono(&lista, 100, 1, 23334));
    assert(prestamo->pagos->montoPagadoCentavos == 33334);
    assert(prestamo->saldoCentavos == 66667);

    temporal = tmpfile();
    assert(temporal != NULL);
    assert(prestamos_reporte(&lista, temporal));
    rewind(temporal);
    bytesLeidos = fread(reporte, 1, sizeof reporte - 1, temporal);
    reporte[bytesLeidos] = '\0';
    fclose(temporal);
    assert(strstr(reporte, "11/2026 (noviembre): 333.34 pagado de 333.34 - PAGADO") != NULL);
    assert(strstr(reporte, "12/2026 (diciembre): 0.00 pagado de 333.34 - NO PAGADO") != NULL);
    assert(strstr(reporte, "01/2027 (enero)") != NULL);
    assert(strstr(reporte, "Saldo pendiente: 666.67") != NULL);

    assert(prestamos_borrar(&lista, 100));
    assert(prestamos_cantidad(&lista) == 0);
    assert(!prestamos_borrar(&lista, 100));
    prestamos_liberar(&lista);
    assert(lista.primero == NULL);

    return 0;
}
