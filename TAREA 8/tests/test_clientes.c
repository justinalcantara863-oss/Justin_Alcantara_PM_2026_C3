#include "../clientes.h"

#include <assert.h>
#include <string.h>

int main(void) {
    ListaClientes lista;
    Cliente *cliente;

    clientes_inicializar(&lista);
    assert(clientes_cantidad(&lista) == 0);

    assert(clientes_agregar(&lista, 1, "Ana Perez", "809-555-0101"));
    assert(clientes_agregar(&lista, 2, "Luis Gomez", "809-555-0102"));
    assert(clientes_cantidad(&lista) == 2);

    cliente = clientes_buscar(&lista, 2);
    assert(cliente != NULL);
    assert(strcmp(cliente->nombre, "Luis Gomez") == 0);
    assert(strcmp(cliente->telefono, "809-555-0102") == 0);

    assert(!clientes_agregar(&lista, 2, "Duplicado", "809-555-0199"));
    assert(!clientes_agregar(&lista, 3, "", "809-555-0103"));
    assert(clientes_buscar(&lista, 99) == NULL);

    assert(clientes_borrar(&lista, 1));
    assert(clientes_buscar(&lista, 1) == NULL);
    assert(clientes_cantidad(&lista) == 1);
    assert(!clientes_borrar(&lista, 1));
    assert(clientes_borrar(&lista, 2));
    assert(lista.primero == NULL);

    assert(clientes_agregar(&lista, 3, "Mia Cruz", "809-555-0103"));
    clientes_liberar(&lista);
    assert(lista.primero == NULL);
    assert(clientes_cantidad(&lista) == 0);

    return 0;
}
