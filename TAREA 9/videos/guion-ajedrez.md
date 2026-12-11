# Guion: Ajedrez en C

Duración sugerida: 7 a 9 minutos (máximo permitido: 10 minutos).

1. **Presentación (30 s).** Explica que es ajedrez local para dos personas, escrito en C con interfaz ncurses.
2. **Estructura (1 min).** Muestra `ajedrez/src/chess.h` y `chess.c` como motor, `ajedrez/src/main.c` como interfaz y `ajedrez/tests/test_chess.c` como pruebas.
3. **Tablero y turnos (1 min).** Explica cómo se representa el tablero y cómo se alternan blancas y negras.
4. **Reglas (2 min).** Describe movimientos legales y seguridad del rey; menciona jaque, jaque mate, ahogado, enroque, captura al paso y promoción.
5. **Controles (1 min).** Flechas mueven el cursor, Enter selecciona y mueve, Q/R/B/N eligen pieza al promocionar, Q sale.
6. **Demostración (2 min).** Ejecuta `.\build\ajedrez.exe`, realiza e2-e4, muestra el cambio de turno y enseña una captura o una posición de jaque si preparaste una.
7. **Pruebas (1 min).** Ejecuta `.\build.ps1` y resume las pruebas de movimientos, reglas especiales y posiciones terminales.
8. **Cierre (20 s).** Indica que las fuentes, pruebas y especificaciones OpenSpec se incluyen en el repositorio.

Antes de grabar, ejecuta `.\build.ps1` desde `TAREA 9` y comprueba que la terminal se vea legible.
