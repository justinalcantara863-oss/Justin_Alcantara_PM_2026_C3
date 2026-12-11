## ADDED Requirements

### Requirement: Ajedrez local con reglas estándar

The game SHALL permitir que dos jugadores locales muevan piezas según las reglas estándar, incluyendo movimientos legales, protección del rey, enroque, captura al paso, promoción, jaque mate y ahogado.

#### Scenario: Movimiento ilegal

- GIVEN una partida de ajedrez en curso
- WHEN un jugador intenta un movimiento ilegal
- THEN el tablero y el jugador activo permanecen sin cambios

### Requirement: Interfaz TUI de ajedrez

The game SHALL mostrar el tablero, las piezas, el cursor y el turno activo mediante ncurses.

#### Scenario: Selección de movimiento

- GIVEN una pieza del jugador activo en una casilla seleccionada
- WHEN el jugador elige un destino legal
- THEN el tablero actualiza las dos casillas y cambia el turno
