#include "../datos_json.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *ruta = "tests/datos_prueba.json";
    ListaClientes clientes;
    ListaVehiculos vehiculos;
    ListaPrestamos prestamos;
    Cliente *cliente;
    Prestamo *prestamo;

    clientes_inicializar(&clientes);
    vehiculos_inicializar(&vehiculos);
    prestamos_inicializar(&prestamos);

    assert(clientes_agregar(&clientes, 1, "Ana \"Mia\" Pérez \\ Jr.", "809-555-0101"));
    assert(vehiculos_agregar(&vehiculos, 10, "Toyota", "Corolla", 2020));
    assert(prestamos_agregar(&prestamos, 100, 1, 10, 100001, 3, 11, 2026));
    assert(prestamos_registrar_abono(&prestamos, 100, 1, 10000));
    assert(prestamos_registrar_abono(&prestamos, 100, 1, 23334));
    assert(prestamos_registrar_abono(&prestamos, 100, 2, 1200));
    assert(datos_json_guardar(ruta, &clientes, &vehiculos, &prestamos));

    assert(clientes_agregar(&clientes, 2, "Temporal", "809-555-0102"));
    assert(datos_json_cargar(ruta, &clientes, &vehiculos, &prestamos));
    assert(clientes_cantidad(&clientes) == 1);
    assert(vehiculos_cantidad(&vehiculos) == 1);
    assert(prestamos_cantidad(&prestamos) == 1);

    cliente = clientes_buscar(&clientes, 1);
    assert(cliente != NULL);
    assert(strcmp(cliente->nombre, "Ana \"Mia\" Pérez \\ Jr.") == 0);
    prestamo = prestamos_buscar(&prestamos, 100);
    assert(prestamo != NULL);
    assert(prestamo->saldoCentavos == 65467);
    assert(prestamo->pagos->montoPagadoCentavos == 33334);
    assert(prestamo->pagos->siguiente->montoPagadoCentavos == 1200);

    {
        FILE *archivo = fopen(ruta, "w");
        assert(archivo != NULL);
        assert(fputs("{ esto no es JSON }", archivo) >= 0);
        fclose(archivo);
    }
    assert(!datos_json_cargar(ruta, &clientes, &vehiculos, &prestamos));
    assert(clientes_cantidad(&clientes) == 1);
    assert(clientes_buscar(&clientes, 1) != NULL);

    clientes_liberar(&clientes);
    vehiculos_liberar(&vehiculos);
    prestamos_liberar(&prestamos);
    remove(ruta);
    return 0;
}
