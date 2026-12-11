# Change: Implementar la Tarea 9

## Why

La publicación del profesor requiere entregar dos juegos escritos en C, ambos con una interfaz TUI, junto con la documentación OpenSpec y material explicativo.

## What Changes

- Crear un juego de ping pong local para dos jugadores.
- Crear un juego de ajedrez local para dos jugadores, con movimientos legales y reglas especiales.
- Mantener la lógica de cada juego separada de su interfaz de terminal.
- Incluir pruebas, instrucciones de compilación y dos guiones para videos explicativos de diez minutos como máximo.

## Capabilities

- `ping-pong`: partida, controles, rebotes, puntaje y fin de juego.
- `chess`: tablero, movimientos legales, turnos, reglas especiales y resultado.

## Impact

- Se agrega `TAREA 9/` al repositorio.
- Se agrega `openspec/` con la configuración del proyecto, especificaciones y documentos del cambio.
- La compilación de la interfaz requiere ncurses disponible en la instalación MinGW de Code::Blocks usada por el proyecto.
