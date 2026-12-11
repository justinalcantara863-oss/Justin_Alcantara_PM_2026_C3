#include "clientes.h"
#include "datos_json.h"
#include "prestamos.h"
#include "vehiculos.h"

#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVO_DATOS "datos.json"

static int leer_linea(const char *mensaje, char *texto, size_t capacidad) {
    size_t longitud;

    printf("%s", mensaje);
    if (fgets(texto, (int)capacidad, stdin) == NULL) return 0;

    longitud = strlen(texto);
    if (longitud > 0 && texto[longitud - 1] == '\n') {
        texto[--longitud] = '\0';
        if (longitud > 0 && texto[longitud - 1] == '\r') {
            texto[--longitud] = '\0';
        }
    } else if (!feof(stdin)) {
        int caracter;
        while ((caracter = getchar()) != '\n' && caracter != EOF) {
        }
        puts("La entrada es demasiado larga.");
        return 0;
    }

    if (texto[0] == '\0') {
        puts("El valor no puede quedar vacio.");
        return 0;
    }
    return 1;
}

static int leer_entero(const char *mensaje, int minimo, int maximo, int *valor) {
    char texto[80];
    char *fin;
    long numero;

    if (!leer_linea(mensaje, texto, sizeof texto)) return 0;
    errno = 0;
    numero = strtol(texto, &fin, 10);
    while (*fin == ' ' || *fin == '\t') ++fin;
    if (errno != 0 || fin == texto || *fin != '\0' || numero < minimo ||
        numero > maximo) {
        puts("Numero fuera del rango permitido.");
        return 0;
    }
    *valor = (int)numero;
    return 1;
}

static int leer_monto(const char *mensaje, int64_t *centavos) {
    char texto[80];
    char *separador;
    char *fin;
    int64_t pesos;
    int fraccion = 0;
    size_t decimales = 0;

    if (!leer_linea(mensaje, texto, sizeof texto)) return 0;
    separador = strchr(texto, '.');
    if (separador == NULL) separador = strchr(texto, ',');
    if (separador != NULL) {
        *separador++ = '\0';
        decimales = strlen(separador);
        if (decimales > 2 ||
            (decimales > 0 && strspn(separador, "0123456789") != decimales)) {
            puts("Escriba como maximo dos decimales (por ejemplo, 1250.50).");
            return 0;
        }
        if (decimales == 1) fraccion = (separador[0] - '0') * 10;
        if (decimales == 2) {
            fraccion = (separador[0] - '0') * 10 + (separador[1] - '0');
        }
    }

    if (texto[0] == '\0' || strspn(texto, "0123456789") != strlen(texto)) {
        puts("El monto debe ser positivo y usar punto o coma decimal.");
        return 0;
    }
    errno = 0;
    pesos = strtoimax(texto, &fin, 10);
    if (errno != 0 || *fin != '\0' || pesos < 0 ||
        pesos > (INT64_MAX - fraccion) / 100 ||
        pesos * 100 + fraccion <= 0) {
        puts("Monto invalido o fuera de rango.");
        return 0;
    }
    *centavos = pesos * 100 + fraccion;
    return 1;
}

static void mostrar_clientes(const ListaClientes *lista) {
    const Cliente *actual = lista->primero;
    if (actual == NULL) puts("No hay clientes registrados.");
    while (actual != NULL) {
        printf("ID %d | %s | %s\n", actual->id, actual->nombre,
               actual->telefono);
        actual = actual->siguiente;
    }
}

static void mostrar_vehiculos(const ListaVehiculos *lista) {
    const Vehiculo *actual = lista->primero;
    if (actual == NULL) puts("No hay vehiculos registrados.");
    while (actual != NULL) {
        printf("ID %d | %s %s | %d\n", actual->id, actual->marca,
               actual->modelo, actual->anio);
        actual = actual->siguiente;
    }
}

static int cliente_tiene_prestamo(const ListaPrestamos *prestamos, int idCliente) {
    const Prestamo *actual = prestamos->primero;
    while (actual != NULL) {
        if (actual->idCliente == idCliente) return 1;
        actual = actual->siguiente;
    }
    return 0;
}

static void alta_cliente(ListaClientes *clientes) {
    int id;
    char nombre[CLIENTE_NOMBRE_MAX + 1];
    char telefono[CLIENTE_TELEFONO_MAX + 1];

    if (!leer_entero("ID del cliente: ", 1, INT_MAX, &id) ||
        !leer_linea("Nombre: ", nombre, sizeof nombre) ||
        !leer_linea("Telefono: ", telefono, sizeof telefono)) {
        return;
    }
    puts(clientes_agregar(clientes, id, nombre, telefono)
             ? "Cliente agregado."
             : "No se pudo agregar; revise el ID y el largo de los campos.");
}

static void buscar_cliente(ListaClientes *clientes) {
    int id;
    Cliente *cliente;

    if (!leer_entero("ID del cliente: ", 1, INT_MAX, &id)) return;
    cliente = clientes_buscar(clientes, id);
    if (cliente == NULL) {
        puts("Cliente no encontrado.");
    } else {
        printf("ID %d | %s | %s\n", cliente->id, cliente->nombre,
               cliente->telefono);
    }
}

static void borrar_cliente(ListaClientes *clientes,
                           const ListaPrestamos *prestamos) {
    int id;
    if (!leer_entero("ID del cliente: ", 1, INT_MAX, &id)) return;
    if (cliente_tiene_prestamo(prestamos, id)) {
        puts("No se puede borrar: el cliente tiene un prestamo asociado.");
    } else {
        puts(clientes_borrar(clientes, id) ? "Cliente borrado."
                                           : "Cliente no encontrado.");
    }
}

static void alta_vehiculo(ListaVehiculos *vehiculos) {
    int id;
    int anio;
    char marca[VEHICULO_MARCA_MAX + 1];
    char modelo[VEHICULO_MODELO_MAX + 1];

    if (!leer_entero("ID del vehiculo: ", 1, INT_MAX, &id) ||
        !leer_linea("Marca: ", marca, sizeof marca) ||
        !leer_linea("Modelo: ", modelo, sizeof modelo) ||
        !leer_entero("Anio (1886 en adelante): ", 1886, 9999, &anio)) {
        return;
    }
    puts(vehiculos_agregar(vehiculos, id, marca, modelo, anio)
             ? "Vehiculo agregado."
             : "No se pudo agregar; revise el ID y el largo de los campos.");
}

static void alta_prestamo(ListaClientes *clientes, ListaVehiculos *vehiculos,
                          ListaPrestamos *prestamos) {
    int id;
    int idCliente;
    int idVehiculo;
    int cuotas;
    int mes;
    int anio;
    int64_t monto;

    if (clientes->primero == NULL || vehiculos->primero == NULL) {
        puts("Registre primero al menos un cliente y un vehiculo.");
        return;
    }
    if (!leer_entero("ID del prestamo: ", 1, INT_MAX, &id) ||
        !leer_entero("ID del cliente: ", 1, INT_MAX, &idCliente)) {
        return;
    }
    if (clientes_buscar(clientes, idCliente) == NULL) {
        puts("Ese cliente no existe.");
        return;
    }
    if (!leer_entero("ID del vehiculo: ", 1, INT_MAX, &idVehiculo)) return;
    if (vehiculos_buscar(vehiculos, idVehiculo) == NULL) {
        puts("Ese vehiculo no existe.");
        return;
    }
    if (!leer_monto("Monto financiado: ", &monto) ||
        !leer_entero("Numero de cuotas (1 a 600): ", 1, 600, &cuotas) ||
        !leer_entero("Mes de la primera cuota (1 a 12): ", 1, 12, &mes) ||
        !leer_entero("Anio de la primera cuota: ", 1886, 9999, &anio)) {
        return;
    }

    puts(prestamos_agregar(prestamos, id, idCliente, idVehiculo, monto,
                           cuotas, mes, anio)
             ? "Prestamo creado sin intereses."
             : "No se pudo crear; revise el ID y los datos ingresados.");
}

static void registrar_abono(ListaPrestamos *prestamos) {
    int id;
    int numeroCuota;
    int64_t monto;
    Prestamo *prestamo;

    if (!leer_entero("ID del prestamo: ", 1, INT_MAX, &id)) return;
    prestamo = prestamos_buscar(prestamos, id);
    if (prestamo == NULL) {
        puts("Prestamo no encontrado.");
        return;
    }
    if (!leer_entero("Numero de cuota: ", 1, prestamo->numeroCuotas,
                     &numeroCuota) ||
        !leer_monto("Monto del abono: ", &monto)) {
        return;
    }
    puts(prestamos_registrar_abono(prestamos, id, numeroCuota, monto)
             ? "Abono registrado."
             : "No se pudo registrar; revise el saldo pendiente de esa cuota.");
}

static int guardar(ListaClientes *clientes, ListaVehiculos *vehiculos,
                   ListaPrestamos *prestamos) {
    if (!datos_json_guardar(ARCHIVO_DATOS, clientes, vehiculos, prestamos)) {
        puts("No se pudieron guardar los datos en datos.json.");
        return 0;
    }
    puts("Datos guardados en datos.json.");
    return 1;
}

static void mostrar_menu(void) {
    puts("\n=== SISTEMA DE PRESTAMOS PARA VEHICULOS ===");
    puts("1. Agregar cliente");
    puts("2. Buscar cliente");
    puts("3. Borrar cliente");
    puts("4. Agregar vehiculo");
    puts("5. Listar clientes y vehiculos");
    puts("6. Crear prestamo");
    puts("7. Registrar abono a una cuota");
    puts("8. Reporte de pagos y saldo");
    puts("9. Guardar datos");
    puts("0. Guardar y salir");
}

int main(void) {
    ListaClientes clientes;
    ListaVehiculos vehiculos;
    ListaPrestamos prestamos;
    int opcion;

    clientes_inicializar(&clientes);
    vehiculos_inicializar(&vehiculos);
    prestamos_inicializar(&prestamos);

    if (datos_json_cargar(ARCHIVO_DATOS, &clientes, &vehiculos, &prestamos)) {
        puts("Datos cargados desde datos.json.");
    } else {
        puts("No se cargaron datos guardados; se inicia una lista vacia.");
    }

    for (;;) {
        mostrar_menu();
        if (!leer_entero("Seleccione una opcion: ", 0, 9, &opcion)) {
            if (feof(stdin)) break;
            continue;
        }

        switch (opcion) {
        case 1:
            alta_cliente(&clientes);
            break;
        case 2:
            buscar_cliente(&clientes);
            break;
        case 3:
            borrar_cliente(&clientes, &prestamos);
            break;
        case 4:
            alta_vehiculo(&vehiculos);
            break;
        case 5:
            mostrar_clientes(&clientes);
            mostrar_vehiculos(&vehiculos);
            break;
        case 6:
            alta_prestamo(&clientes, &vehiculos, &prestamos);
            break;
        case 7:
            registrar_abono(&prestamos);
            break;
        case 8:
            if (!prestamos_reporte(&prestamos, stdout)) {
                puts("No se pudo generar el reporte.");
            }
            break;
        case 9:
            guardar(&clientes, &vehiculos, &prestamos);
            break;
        case 0:
            guardar(&clientes, &vehiculos, &prestamos);
            goto fin;
        }
    }

fin:
    clientes_liberar(&clientes);
    vehiculos_liberar(&vehiculos);
    prestamos_liberar(&prestamos);
    return 0;
}
