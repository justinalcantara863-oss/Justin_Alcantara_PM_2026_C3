## ADDED Requirements

### Requirement: Juego local de ping pong

The game SHALL permitir a dos jugadores controlar paletas desde el teclado, rebotar la pelota en las paredes y las paletas, sumar puntos cuando el rival falle y finalizar al llegar a siete puntos.

#### Scenario: Victoria por puntuación

- GIVEN una partida de ping pong en curso
- WHEN un jugador alcanza siete puntos
- THEN la partida se detiene y muestra el ganador

### Requirement: Interfaz TUI de ping pong

The game SHALL presentar la cancha, las paletas, la pelota, los controles y el marcador mediante ncurses en la terminal.

#### Scenario: Pantalla pequeña

- WHEN la terminal no tiene el tamaño mínimo para la cancha
- THEN el juego informa el tamaño requerido y termina sin dibujar fuera de los límites
