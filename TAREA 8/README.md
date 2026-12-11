# Tarea 8: Sistema de préstamos para vehículos

Proyecto en C para la asignatura Programación para Mecatrónicos.

## Requisitos de la publicación

- Gestionar marca, modelo y año del vehículo.
- Agregar, buscar y borrar clientes.
- Usar listas enlazadas y memoria dinámica.
- Guardar la información en archivos JSON.
- Registrar abonos y administrar pagos mensuales.
- Mostrar un reporte con los meses, pagos realizados y pendientes, y saldo.

## Avance por módulos

1. **Clientes**: lista enlazada dinámica con agregar, buscar y borrar. Pruebas pasadas.
2. **Vehículos**: lista enlazada dinámica con marca, modelo y año. Incluye pruebas del módulo.
3. **Préstamos**: cuotas mensuales iguales, calendario, abonos parciales y reporte de saldo. Incluye pruebas del módulo.
4. **Persistencia JSON**: guardar y cargar las tres listas, los vencimientos y los abonos; validar referencias y conservar datos en memoria si el archivo no es válido. Incluye pruebas del módulo.
5. **Menú e integración**: altas y búsquedas, validación de relaciones, reporte, guardado y recarga probados de extremo a extremo.

Las cuotas se calculan sin intereses. Se guarda el dinero en centavos enteros para evitar errores de redondeo; si la división deja centavos sobrantes, se distribuyen entre las primeras cuotas. Los abonos se aplican a una cuota seleccionada y no pueden exceder su saldo.

El lector JSON espera el esquema creado por este programa: cuatro arreglos (`clientes`, `vehiculos`, `prestamos` y `abonos`) con sus campos en el orden que escribe el guardado. Los archivos se guardan en `datos.json` junto al programa.

## Compilar y ejecutar las pruebas de los módulos

Desde esta carpeta, usando GCC o Clang:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror clientes.c tests/test_clientes.c -o test_clientes
./test_clientes
```

Si la prueba termina sin mensajes ni errores, las comprobaciones del módulo pasaron.
En Windows con Code::Blocks instalado en su ruta habitual, usa PowerShell desde esta carpeta:

```powershell
$gcc = 'C:\Program Files\CodeBlocks\MinGW\bin\gcc.exe'
$env:PATH = "C:\Program Files\CodeBlocks\MinGW\bin;$env:PATH"
& $gcc -std=c11 -Wall -Wextra -Wpedantic -Werror .\clientes.c .\tests\test_clientes.c -o .\test_clientes.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\test_clientes.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $gcc -std=c11 -Wall -Wextra -Wpedantic -Werror .\vehiculos.c .\tests\test_vehiculos.c -o .\test_vehiculos.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\test_vehiculos.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $gcc -std=c11 -Wall -Wextra -Wpedantic -Werror .\prestamos.c .\tests\test_prestamos.c -o .\test_prestamos.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\test_prestamos.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $gcc -std=c11 -Wall -Wextra -Wpedantic -Werror .\clientes.c .\vehiculos.c .\prestamos.c .\datos_json.c .\tests\test_datos_json.c -o .\test_datos_json.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& .\test_datos_json.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
```

Para compilar el programa completo desde esta carpeta:

```powershell
& $gcc -std=c11 -Wall -Wextra -Wpedantic -Werror .\main.c .\clientes.c .\vehiculos.c .\prestamos.c .\datos_json.c -o .\sistema_prestamos.exe
if ($LASTEXITCODE -eq 0) { .\sistema_prestamos.exe }
```
