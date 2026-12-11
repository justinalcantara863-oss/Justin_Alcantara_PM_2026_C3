# Ping Pong

## Purpose

Definir un juego local de ping pong para dos personas, ejecutado en una terminal con una interfaz TUI.

## Requirements

### Requirement: Mostrar una cancha jugable

The game SHALL mostrar la cancha, la pelota, ambas paletas y el marcador en una interfaz TUI.

#### Scenario: Inicio de una partida

- WHEN una persona inicia el programa
- THEN la cancha aparece con la pelota y las paletas en posiciones iniciales
- AND el marcador de ambos lados comienza en cero

### Requirement: Controlar las paletas

The game SHALL permitir que cada jugador mueva su paleta sin salir de los límites de la cancha.

#### Scenario: Movimiento de los jugadores

- WHEN el jugador izquierdo presiona W o S
- THEN la paleta izquierda se mueve hacia arriba o hacia abajo
- WHEN el jugador derecho presiona la flecha arriba o abajo
- THEN la paleta derecha se mueve hacia arriba o hacia abajo

### Requirement: Rebotar la pelota y anotar

The game SHALL rebotar la pelota contra los bordes superior e inferior y contra la paleta que alcance.

#### Scenario: Un jugador deja pasar la pelota

- WHEN la pelota cruza el borde detrás de una paleta
- THEN el jugador contrario recibe un punto
- AND la pelota vuelve al centro para continuar la partida

### Requirement: Terminar una partida

The game SHALL declarar ganador al primer jugador que alcance siete puntos.

#### Scenario: Un jugador alcanza la puntuación objetivo

- WHEN el marcador de un jugador llega a siete
- THEN la partida se detiene y el TUI anuncia quién ganó
- AND la persona puede iniciar una nueva partida o salir
