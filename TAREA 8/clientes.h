#ifndef CLIENTES_H
#define CLIENTES_H

#define CLIENTE_NOMBRE_MAX 99
#define CLIENTE_TELEFONO_MAX 19

typedef struct Cliente {
    int id;
    char nombre[CLIENTE_NOMBRE_MAX + 1];
    char telefono[CLIENTE_TELEFONO_MAX + 1];
    struct Cliente *siguiente;
} Cliente;

typedef struct {
    Cliente *primero;
} ListaClientes;

void clientes_inicializar(ListaClientes *lista);
int clientes_agregar(ListaClientes *lista, int id, const char *nombre,
                     const char *telefono);
Cliente *clientes_buscar(ListaClientes *lista, int id);
int clientes_borrar(ListaClientes *lista, int id);
int clientes_cantidad(const ListaClientes *lista);
void clientes_liberar(ListaClientes *lista);

#endif
