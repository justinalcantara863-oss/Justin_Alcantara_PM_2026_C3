# Tarea 9: Ping Pong y Ajedrez

Dos juegos locales en C con interfaz TUI mediante ncurses.

## Requisitos

- Ping pong en C, con una interfaz TUI.
- Ajedrez para dos jugadores, con una interfaz TUI.
- Documentación OpenSpec incluida en la raíz del repositorio.
- Dos videos explicativos, cada uno de diez minutos como máximo.

## Controles

- **Ping pong:** jugador izquierdo con `W`/`S`, jugador derecho con flechas arriba/abajo, `Q` para salir. Gana quien llegue a siete puntos.
- **Ajedrez:** flechas para mover el cursor, `Enter` para seleccionar y mover, `Q` para salir. Una promoción solicita `Q`, `R`, `B` o `N`.
- Las piezas blancas se muestran en mayúscula y las negras en minúscula.

## Compilación

Desde PowerShell, en esta carpeta, ejecuta `.\build.ps1`. El script compila y ejecuta las pruebas de ambos motores, y luego compila los dos juegos.

Para jugarlos, mantén `C:\Program Files\CodeBlocks\MinGW\bin` en `PATH` para que Windows encuentre `libncurses6.dll`, y ejecuta `.\build\ping_pong.exe` o `.\build\ajedrez.exe`.

La interfaz usa la biblioteca ncurses incluida con el MinGW de Code::Blocks instalado en el equipo. El archivo `deps/ncurses/libncurses6.def` crea la biblioteca de importación durante la compilación; el DLL de ejecución permanece en la instalación local de MinGW.

## Videos

Graba dos videos explicativos de diez minutos como máximo y añade sus enlaces en `videos/ENLACES.md` cuando estén publicados.
