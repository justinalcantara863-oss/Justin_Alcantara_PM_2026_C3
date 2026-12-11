# Diseño: Tarea 9

## Estructura

- `TAREA 9/ping_pong/src/pong.c` contiene estado y reglas de ping pong.
- `TAREA 9/ping_pong/src/main.c` dibuja la cancha y lee controles con ncurses.
- `TAREA 9/ajedrez/src/chess.c` contiene el tablero, movimientos y reglas de ajedrez.
- `TAREA 9/ajedrez/src/main.c` dibuja el tablero y controla la selección con ncurses.
- Cada juego tiene pruebas de consola independientes de ncurses.

## Interfaz

La interfaz usa funciones ncurses para limpiar y redibujar la pantalla, leer teclas sin eco y permitir el movimiento del cursor. Los juegos mantienen sus propias reglas en módulos sin dependencia de la pantalla.

## Entorno de compilación

El equipo de trabajo usa GCC/MinGW en Windows y contiene `libncurses6.dll` en `C:\Program Files\CodeBlocks\MinGW\bin`. Se incluye un archivo de definición para crear la biblioteca de importación MinGW; las instrucciones de compilación verifican que la DLL de ejecución esté disponible en `PATH`.

## Decisiones de juego

- Ping pong: dos personas, controles de teclado y siete puntos para ganar.
- Ajedrez: dos personas en el mismo equipo; movimientos legales, jaque, jaque mate, ahogado, enroque, captura al paso y promoción.
- No se incluye reloj, red ni jugador automático, porque la publicación no los solicita.
