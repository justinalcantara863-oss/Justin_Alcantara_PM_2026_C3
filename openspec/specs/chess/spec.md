# Ajedrez

## Purpose

Definir una partida de ajedrez local para dos personas en una terminal con una interfaz TUI.

## Requirements

### Requirement: Mostrar el tablero y el turno

The game SHALL mostrar las 64 casillas, las piezas, la posición del cursor y el jugador que debe mover.

#### Scenario: Inicio de la partida

- WHEN una persona inicia el programa
- THEN se muestra la posición inicial estándar de las piezas
- AND las blancas tienen el primer turno

### Requirement: Aceptar movimientos legales

The game SHALL aplicar los movimientos legales de cada pieza y rechazar los movimientos que no correspondan a las reglas del ajedrez.

#### Scenario: Movimiento no válido

- WHEN una persona selecciona una pieza y un destino no legal
- THEN el tablero y el turno permanecen iguales
- AND el TUI informa que el movimiento no es válido

### Requirement: Proteger al rey

The game SHALL impedir un movimiento que deje al rey del jugador activo bajo ataque.

#### Scenario: El rey quedaría en jaque

- WHEN un movimiento dejaría al rey propio bajo ataque
- THEN el movimiento se rechaza y el turno no cambia

### Requirement: Completar las reglas especiales

The game SHALL admitir enroque, captura al paso y promoción de peones de acuerdo con las reglas estándar.

#### Scenario: Promoción de peón

- WHEN un peón alcanza la última fila
- THEN la persona elige reina, torre, alfil o caballo
- AND la pieza se reemplaza y el turno continúa

### Requirement: Detectar el resultado

The game SHALL reconocer jaque, jaque mate y ahogado.

#### Scenario: Jaque mate o ahogado

- WHEN el jugador activo está en jaque y no tiene movimientos legales
- THEN el TUI declara jaque mate y muestra el ganador
- WHEN el jugador activo no está en jaque y no tiene movimientos legales
- THEN el TUI declara tablas por ahogado
