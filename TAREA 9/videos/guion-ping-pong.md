# Guion: Ping Pong en C

Duración sugerida: 5 a 7 minutos (máximo permitido: 10 minutos).

1. **Presentación (30 s).** Explica que es un ping pong local para dos jugadores hecho en C con interfaz ncurses.
2. **Estructura (1 min).** Muestra `ping_pong/src/pong.h` y `pong.c` como motor y `ping_pong/src/main.c` como interfaz. Explica por qué las reglas están separadas de la pantalla.
3. **Estado del juego (1 min).** Enseña pelota, velocidad, paletas, marcador y límite de siete puntos.
4. **Controles (1 min).** Jugador izquierdo: W/S. Jugador derecho: flechas arriba/abajo. Q termina la partida.
5. **Demostración (1 a 2 min).** Ejecuta `.\build\ping_pong.exe`, mueve ambas paletas y deja que se vea un rebote y un punto.
6. **Pruebas (1 min).** Enseña `ping_pong/tests/test_pong.c` y ejecuta `.\build.ps1`. Resume las pruebas de movimiento, límites, rebote y puntuación.
7. **Cierre (20 s).** Indica que el código, OpenSpec y pruebas están incluidos en el repositorio.

Antes de grabar, ejecuta `.\build.ps1` desde `TAREA 9` y comprueba que la terminal se vea legible.
