#include "datos_json.h"

#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *cursor;
} ParserJson;

static void espacios(ParserJson *parser) {
    while (isspace((unsigned char)*parser->cursor)) {
        ++parser->cursor;
    }
}

static int consumir(ParserJson *parser, char esperado) {
    espacios(parser);
    if (*parser->cursor != esperado) {
        return 0;
    }
    ++parser->cursor;
    return 1;
}

static int escribir_cadena(FILE *archivo, const char *texto) {
    const unsigned char *actual = (const unsigned char *)texto;

    if (fputc('"', archivo) == EOF) {
        return 0;
    }
    while (*actual != '\0') {
        switch (*actual) {
        case '"':
            if (fputs("\\\"", archivo) == EOF) return 0;
            break;
        case '\\':
            if (fputs("\\\\", archivo) == EOF) return 0;
            break;
        case '\b':
            if (fputs("\\b", archivo) == EOF) return 0;
            break;
        case '\f':
            if (fputs("\\f", archivo) == EOF) return 0;
            break;
        case '\n':
            if (fputs("\\n", archivo) == EOF) return 0;
            break;
        case '\r':
            if (fputs("\\r", archivo) == EOF) return 0;
            break;
        case '\t':
            if (fputs("\\t", archivo) == EOF) return 0;
            break;
        default:
            if (*actual < 0x20) {
                if (fprintf(archivo, "\\u%04x", (unsigned int)*actual) < 0) {
                    return 0;
                }
            } else if (fputc(*actual, archivo) == EOF) {
                return 0;
            }
        }
        ++actual;
    }
    return fputc('"', archivo) != EOF;
}

static int escribir_clientes(FILE *archivo, const ListaClientes *lista) {
    const Cliente *actual = lista->primero;
    int primero = 1;

    if (fputc('[', archivo) == EOF) return 0;
    while (actual != NULL) {
        if ((!primero && fputc(',', archivo) == EOF) ||
            fprintf(archivo, "{\"id\":%d,\"nombre\":", actual->id) < 0 ||
            !escribir_cadena(archivo, actual->nombre) ||
            fputs(",\"telefono\":", archivo) == EOF ||
            !escribir_cadena(archivo, actual->telefono) ||
            fputc('}', archivo) == EOF) {
            return 0;
        }
        primero = 0;
        actual = actual->siguiente;
    }
    return fputc(']', archivo) != EOF;
}

static int escribir_vehiculos(FILE *archivo, const ListaVehiculos *lista) {
    const Vehiculo *actual = lista->primero;
    int primero = 1;

    if (fputc('[', archivo) == EOF) return 0;
    while (actual != NULL) {
        if ((!primero && fputc(',', archivo) == EOF) ||
            fprintf(archivo, "{\"id\":%d,\"marca\":", actual->id) < 0 ||
            !escribir_cadena(archivo, actual->marca) ||
            fputs(",\"modelo\":", archivo) == EOF ||
            !escribir_cadena(archivo, actual->modelo) ||
            fprintf(archivo, ",\"anio\":%d}", actual->anio) < 0) {
            return 0;
        }
        primero = 0;
        actual = actual->siguiente;
    }
    return fputc(']', archivo) != EOF;
}

static int escribir_prestamos(FILE *archivo, const ListaPrestamos *lista) {
    const Prestamo *actual = lista->primero;
    int primero = 1;

    if (fputc('[', archivo) == EOF) return 0;
    while (actual != NULL) {
        if (actual->pagos == NULL || (!primero && fputc(',', archivo) == EOF) ||
            fprintf(archivo,
                    "{\"id\":%d,\"idCliente\":%d,\"idVehiculo\":%d,"
                    "\"montoCentavos\":%" PRId64 ",\"numeroCuotas\":%d,"
                    "\"mesInicio\":%d,\"anioInicio\":%d}",
                    actual->id, actual->idCliente, actual->idVehiculo,
                    actual->montoFinanciadoCentavos, actual->numeroCuotas,
                    actual->pagos->mes, actual->pagos->anio) < 0) {
            return 0;
        }
        primero = 0;
        actual = actual->siguiente;
    }
    return fputc(']', archivo) != EOF;
}

static int escribir_abonos(FILE *archivo, const ListaPrestamos *lista) {
    const Prestamo *prestamo = lista->primero;
    int primero = 1;

    if (fputc('[', archivo) == EOF) return 0;
    while (prestamo != NULL) {
        const PagoMensual *pago = prestamo->pagos;
        while (pago != NULL) {
            if (pago->montoPagadoCentavos > 0) {
                if ((!primero && fputc(',', archivo) == EOF) ||
                    fprintf(archivo,
                            "{\"idPrestamo\":%d,\"numeroCuota\":%d,"
                            "\"montoCentavos\":%" PRId64 "}",
                            prestamo->id, pago->numero,
                            pago->montoPagadoCentavos) < 0) {
                    return 0;
                }
                primero = 0;
            }
            pago = pago->siguiente;
        }
        prestamo = prestamo->siguiente;
    }
    return fputc(']', archivo) != EOF;
}

static int prestamos_referencias_validas(const ListaClientes *clientes,
                                         const ListaVehiculos *vehiculos,
                                         const ListaPrestamos *prestamos) {
    const Prestamo *prestamo = prestamos->primero;

    while (prestamo != NULL) {
        const Cliente *cliente = clientes->primero;
        const Vehiculo *vehiculo = vehiculos->primero;
        int encontroCliente = 0;
        int encontroVehiculo = 0;

        while (cliente != NULL) {
            if (cliente->id == prestamo->idCliente) encontroCliente = 1;
            cliente = cliente->siguiente;
        }
        while (vehiculo != NULL) {
            if (vehiculo->id == prestamo->idVehiculo) encontroVehiculo = 1;
            vehiculo = vehiculo->siguiente;
        }
        if (!encontroCliente || !encontroVehiculo) return 0;
        prestamo = prestamo->siguiente;
    }
    return 1;
}

int datos_json_guardar(const char *ruta, const ListaClientes *clientes,
                       const ListaVehiculos *vehiculos,
                       const ListaPrestamos *prestamos) {
    FILE *archivo;
    int correcto;

    if (ruta == NULL || clientes == NULL || vehiculos == NULL ||
        prestamos == NULL ||
        !prestamos_referencias_validas(clientes, vehiculos, prestamos)) {
        return 0;
    }

    archivo = fopen(ruta, "w");
    if (archivo == NULL) return 0;

    correcto = fputs("{\n  \"clientes\":", archivo) != EOF &&
               escribir_clientes(archivo, clientes) &&
               fputs(",\n  \"vehiculos\":", archivo) != EOF &&
               escribir_vehiculos(archivo, vehiculos) &&
               fputs(",\n  \"prestamos\":", archivo) != EOF &&
               escribir_prestamos(archivo, prestamos) &&
               fputs(",\n  \"abonos\":", archivo) != EOF &&
               escribir_abonos(archivo, prestamos) &&
               fputs("\n}\n", archivo) != EOF;

    if (fclose(archivo) != 0) correcto = 0;
    return correcto;
}

static int agregar_byte(char *salida, size_t capacidad, size_t *longitud,
                        unsigned char byte) {
    if (*longitud + 1 >= capacidad) return 0;
    salida[(*longitud)++] = (char)byte;
    salida[*longitud] = '\0';
    return 1;
}

static int agregar_unicode(char *salida, size_t capacidad, size_t *longitud,
                           unsigned int codigo) {
    if (codigo == 0 || codigo > 0x10ffff ||
        (codigo >= 0xd800 && codigo <= 0xdfff)) {
        return 0;
    }
    if (codigo <= 0x7f) {
        return agregar_byte(salida, capacidad, longitud,
                            (unsigned char)codigo);
    }
    if (codigo <= 0x7ff) {
        return agregar_byte(salida, capacidad, longitud,
                            (unsigned char)(0xc0 | (codigo >> 6))) &&
               agregar_byte(salida, capacidad, longitud,
                            (unsigned char)(0x80 | (codigo & 0x3f)));
    }
    if (codigo <= 0xffff) {
        return agregar_byte(salida, capacidad, longitud,
                            (unsigned char)(0xe0 | (codigo >> 12))) &&
               agregar_byte(salida, capacidad, longitud,
                            (unsigned char)(0x80 | ((codigo >> 6) & 0x3f))) &&
               agregar_byte(salida, capacidad, longitud,
                            (unsigned char)(0x80 | (codigo & 0x3f)));
    }
    return agregar_byte(salida, capacidad, longitud,
                        (unsigned char)(0xf0 | (codigo >> 18))) &&
           agregar_byte(salida, capacidad, longitud,
                        (unsigned char)(0x80 | ((codigo >> 12) & 0x3f))) &&
           agregar_byte(salida, capacidad, longitud,
                        (unsigned char)(0x80 | ((codigo >> 6) & 0x3f))) &&
           agregar_byte(salida, capacidad, longitud,
                        (unsigned char)(0x80 | (codigo & 0x3f)));
}

static int digito_hexadecimal(char caracter) {
    if (caracter >= '0' && caracter <= '9') return caracter - '0';
    if (caracter >= 'a' && caracter <= 'f') return caracter - 'a' + 10;
    if (caracter >= 'A' && caracter <= 'F') return caracter - 'A' + 10;
    return -1;
}

static int leer_hexadecimal(ParserJson *parser, unsigned int *codigo) {
    unsigned int valor = 0;
    for (int i = 0; i < 4; ++i) {
        int digito;
        if (*parser->cursor == '\0') return 0;
        digito = digito_hexadecimal(*parser->cursor++);
        if (digito < 0) return 0;
        valor = (valor << 4) | (unsigned int)digito;
    }
    *codigo = valor;
    return 1;
}

static int leer_cadena(ParserJson *parser, char *salida, size_t capacidad) {
    size_t longitud = 0;

    espacios(parser);
    if (*parser->cursor++ != '"' || capacidad == 0) return 0;
    salida[0] = '\0';

    while (*parser->cursor != '\0' && *parser->cursor != '"') {
        unsigned char caracter = (unsigned char)*parser->cursor++;
        if (caracter < 0x20) return 0;

        if (caracter != '\\') {
            if (!agregar_byte(salida, capacidad, &longitud, caracter)) return 0;
            continue;
        }

        caracter = (unsigned char)*parser->cursor++;
        switch (caracter) {
        case '"':
        case '\\':
        case '/':
            if (!agregar_byte(salida, capacidad, &longitud, caracter)) return 0;
            break;
        case 'b':
            if (!agregar_byte(salida, capacidad, &longitud, '\b')) return 0;
            break;
        case 'f':
            if (!agregar_byte(salida, capacidad, &longitud, '\f')) return 0;
            break;
        case 'n':
            if (!agregar_byte(salida, capacidad, &longitud, '\n')) return 0;
            break;
        case 'r':
            if (!agregar_byte(salida, capacidad, &longitud, '\r')) return 0;
            break;
        case 't':
            if (!agregar_byte(salida, capacidad, &longitud, '\t')) return 0;
            break;
        case 'u': {
            unsigned int codigo;
            if (!leer_hexadecimal(parser, &codigo)) return 0;
            if (codigo >= 0xd800 && codigo <= 0xdbff) {
                unsigned int bajo;
                if (parser->cursor[0] != '\\' || parser->cursor[1] != 'u') {
                    return 0;
                }
                parser->cursor += 2;
                if (!leer_hexadecimal(parser, &bajo) || bajo < 0xdc00 ||
                    bajo > 0xdfff) {
                    return 0;
                }
                codigo = 0x10000 + ((codigo - 0xd800) << 10) +
                         (bajo - 0xdc00);
            }
            if (!agregar_unicode(salida, capacidad, &longitud, codigo)) return 0;
            break;
        }
        default:
            return 0;
        }
    }

    if (*parser->cursor != '"') return 0;
    ++parser->cursor;
    return 1;
}

static int leer_entero(ParserJson *parser, int64_t *valor) {
    const char *inicio;
    char *fin;
    long long leido;

    espacios(parser);
    inicio = parser->cursor;
    if (*parser->cursor == '0') {
        ++parser->cursor;
        if (isdigit((unsigned char)*parser->cursor)) return 0;
    } else {
        if (!isdigit((unsigned char)*parser->cursor)) return 0;
        while (isdigit((unsigned char)*parser->cursor)) ++parser->cursor;
    }

    errno = 0;
    leido = strtoll(inicio, &fin, 10);
    if (errno == ERANGE || fin != parser->cursor ||
        leido < 0 || leido > INT64_MAX) {
        return 0;
    }
    *valor = (int64_t)leido;
    return 1;
}

static int leer_clave(ParserJson *parser, const char *esperada) {
    char clave[32];
    return leer_cadena(parser, clave, sizeof clave) &&
           strcmp(clave, esperada) == 0 && consumir(parser, ':');
}

static int leer_cliente(ParserJson *parser, ListaClientes *lista) {
    int64_t id;
    char nombre[CLIENTE_NOMBRE_MAX + 1];
    char telefono[CLIENTE_TELEFONO_MAX + 1];

    if (!consumir(parser, '{') || !leer_clave(parser, "id") ||
        !leer_entero(parser, &id) || id > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "nombre") ||
        !leer_cadena(parser, nombre, sizeof nombre) || !consumir(parser, ',') ||
        !leer_clave(parser, "telefono") ||
        !leer_cadena(parser, telefono, sizeof telefono) ||
        !consumir(parser, '}')) {
        return 0;
    }
    return clientes_agregar(lista, (int)id, nombre, telefono);
}

static int leer_vehiculo(ParserJson *parser, ListaVehiculos *lista) {
    int64_t id;
    int64_t anio;
    char marca[VEHICULO_MARCA_MAX + 1];
    char modelo[VEHICULO_MODELO_MAX + 1];

    if (!consumir(parser, '{') || !leer_clave(parser, "id") ||
        !leer_entero(parser, &id) || id > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "marca") || !leer_cadena(parser, marca, sizeof marca) ||
        !consumir(parser, ',') || !leer_clave(parser, "modelo") ||
        !leer_cadena(parser, modelo, sizeof modelo) || !consumir(parser, ',') ||
        !leer_clave(parser, "anio") || !leer_entero(parser, &anio) ||
        anio > INT_MAX || !consumir(parser, '}')) {
        return 0;
    }
    return vehiculos_agregar(lista, (int)id, marca, modelo, (int)anio);
}

static int leer_prestamo(ParserJson *parser, ListaPrestamos *lista) {
    int64_t id;
    int64_t idCliente;
    int64_t idVehiculo;
    int64_t monto;
    int64_t cuotas;
    int64_t mes;
    int64_t anio;

    if (!consumir(parser, '{') || !leer_clave(parser, "id") ||
        !leer_entero(parser, &id) || id > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "idCliente") || !leer_entero(parser, &idCliente) ||
        idCliente > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "idVehiculo") || !leer_entero(parser, &idVehiculo) ||
        idVehiculo > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "montoCentavos") || !leer_entero(parser, &monto) ||
        !consumir(parser, ',') || !leer_clave(parser, "numeroCuotas") ||
        !leer_entero(parser, &cuotas) || cuotas > INT_MAX ||
        !consumir(parser, ',') || !leer_clave(parser, "mesInicio") ||
        !leer_entero(parser, &mes) || mes > INT_MAX || !consumir(parser, ',') ||
        !leer_clave(parser, "anioInicio") || !leer_entero(parser, &anio) ||
        anio > INT_MAX || !consumir(parser, '}')) {
        return 0;
    }

    return prestamos_agregar(lista, (int)id, (int)idCliente, (int)idVehiculo,
                             monto, (int)cuotas, (int)mes, (int)anio);
}

static int leer_abono(ParserJson *parser, ListaPrestamos *lista) {
    int64_t idPrestamo;
    int64_t numeroCuota;
    int64_t monto;

    if (!consumir(parser, '{') || !leer_clave(parser, "idPrestamo") ||
        !leer_entero(parser, &idPrestamo) || idPrestamo > INT_MAX ||
        !consumir(parser, ',') || !leer_clave(parser, "numeroCuota") ||
        !leer_entero(parser, &numeroCuota) || numeroCuota > INT_MAX ||
        !consumir(parser, ',') || !leer_clave(parser, "montoCentavos") ||
        !leer_entero(parser, &monto) || !consumir(parser, '}')) {
        return 0;
    }
    return prestamos_registrar_abono(lista, (int)idPrestamo,
                                     (int)numeroCuota, monto);
}

static int leer_arreglo(ParserJson *parser, int (*leerElemento)(ParserJson *, void *),
                        void *lista) {
    if (!consumir(parser, '[')) return 0;
    espacios(parser);
    if (*parser->cursor == ']') {
        ++parser->cursor;
        return 1;
    }

    for (;;) {
        if (!leerElemento(parser, lista)) return 0;
        espacios(parser);
        if (*parser->cursor == ']') {
            ++parser->cursor;
            return 1;
        }
        if (!consumir(parser, ',')) return 0;
    }
}

static int leer_cliente_elemento(ParserJson *parser, void *lista) {
    return leer_cliente(parser, (ListaClientes *)lista);
}

static int leer_vehiculo_elemento(ParserJson *parser, void *lista) {
    return leer_vehiculo(parser, (ListaVehiculos *)lista);
}

static int leer_prestamo_elemento(ParserJson *parser, void *lista) {
    return leer_prestamo(parser, (ListaPrestamos *)lista);
}

static int leer_abono_elemento(ParserJson *parser, void *lista) {
    return leer_abono(parser, (ListaPrestamos *)lista);
}

static int leer_documento(ParserJson *parser, ListaClientes *clientes,
                          ListaVehiculos *vehiculos, ListaPrestamos *prestamos) {
    if (!consumir(parser, '{') || !leer_clave(parser, "clientes") ||
        !leer_arreglo(parser, leer_cliente_elemento, clientes) ||
        !consumir(parser, ',') || !leer_clave(parser, "vehiculos") ||
        !leer_arreglo(parser, leer_vehiculo_elemento, vehiculos) ||
        !consumir(parser, ',') || !leer_clave(parser, "prestamos") ||
        !leer_arreglo(parser, leer_prestamo_elemento, prestamos) ||
        !consumir(parser, ',') || !leer_clave(parser, "abonos") ||
        !leer_arreglo(parser, leer_abono_elemento, prestamos) ||
        !consumir(parser, '}')) {
        return 0;
    }
    espacios(parser);
    return *parser->cursor == '\0' &&
           prestamos_referencias_validas(clientes, vehiculos, prestamos);
}

int datos_json_cargar(const char *ruta, ListaClientes *clientes,
                      ListaVehiculos *vehiculos, ListaPrestamos *prestamos) {
    FILE *archivo;
    long tamano;
    size_t tamanoBytes;
    char *contenido;
    size_t leidos;
    ParserJson parser;
    ListaClientes nuevosClientes;
    ListaVehiculos nuevosVehiculos;
    ListaPrestamos nuevosPrestamos;
    int correcto;

    if (ruta == NULL || clientes == NULL || vehiculos == NULL ||
        prestamos == NULL) {
        return 0;
    }

    archivo = fopen(ruta, "rb");
    if (archivo == NULL) return 0;
    if (fseek(archivo, 0, SEEK_END) != 0 || (tamano = ftell(archivo)) < 0) {
        fclose(archivo);
        return 0;
    }
    tamanoBytes = (size_t)tamano;
    if ((long)tamanoBytes != tamano || tamanoBytes == SIZE_MAX ||
        fseek(archivo, 0, SEEK_SET) != 0) {
        fclose(archivo);
        return 0;
    }

    contenido = (char *)malloc(tamanoBytes + 1);
    if (contenido == NULL) {
        fclose(archivo);
        return 0;
    }
    leidos = fread(contenido, 1, tamanoBytes, archivo);
    if (fclose(archivo) != 0 || leidos != tamanoBytes ||
        memchr(contenido, '\0', leidos) != NULL) {
        free(contenido);
        return 0;
    }
    contenido[leidos] = '\0';

    clientes_inicializar(&nuevosClientes);
    vehiculos_inicializar(&nuevosVehiculos);
    prestamos_inicializar(&nuevosPrestamos);
    parser.cursor = contenido;
    correcto = leer_documento(&parser, &nuevosClientes, &nuevosVehiculos,
                              &nuevosPrestamos);
    free(contenido);

    if (!correcto) {
        clientes_liberar(&nuevosClientes);
        vehiculos_liberar(&nuevosVehiculos);
        prestamos_liberar(&nuevosPrestamos);
        return 0;
    }

    clientes_liberar(clientes);
    vehiculos_liberar(vehiculos);
    prestamos_liberar(prestamos);
    *clientes = nuevosClientes;
    *vehiculos = nuevosVehiculos;
    *prestamos = nuevosPrestamos;
    return 1;
}
