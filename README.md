# Europa 1914

Videojuego de estrategia por turnos en C++17 ambientado en Europa en 1914. El jugador
controla un país del mapa (15 países, 62 provincias), administra recursos, construye
edificios, produce unidades y conquista provincias enemigas con un sistema de combate
automático; los demás países los controla la computadora. La interfaz gráfica usa raylib.
El proyecto incluye una jerarquía polimórfica, sobrecarga de operadores, plantillas,
excepciones propias, persistencia binaria y un cálculo de producción concurrente con
su benchmark.

Autor: Héctor Manuel Araiza Orozco

## Requisitos

| Para... | Necesitas |
|---|---|
| Compilar y correr el **benchmark** | `g++` con soporte de C++17 y `make`. **No** necesita raylib. |
| Compilar y jugar el **juego** | Lo anterior, más [raylib](https://github.com/raysan5/raylib) 5.x |

Instalar raylib:

- **Windows (MSYS2 UCRT64):** `pacman -S mingw-w64-ucrt-x86_64-raylib mingw-w64-ucrt-x86_64-gcc make`
- **macOS (Homebrew):** `brew install raylib`
- **Linux:** instalar desde el gestor de paquetes si tu distribución la incluye, o
  compilarla siguiendo la guía oficial de raylib. Se necesitan además las librerías de
  desarrollo de X11 y OpenGL.

## Compilar

```bash
make          # genera build/Europa1914 (build/Europa1914.exe en Windows)
```

Compila con `g++ -std=c++17 -Wall` y sin advertencias. Para empezar de cero: `make clean && make`.

## Ejecutar

Desde la **raíz del repositorio** (el juego lee los archivos de `data/` con rutas relativas):

```bash
make run
# o directamente:
./build/Europa1914
```

Controles principales:

- Clic izquierdo sobre una provincia: seleccionarla.
- Antes de empezar, elegir país con el botón correspondiente.
- **Construir:** edificios en provincias propias.
- **Trasladar unidades:** elegir una provincia propia con unidades y luego el destino.
  Si el destino es de otro país conectado, ocurre un combate: si el atacante gana,
  conquista la provincia y el ejército restante es (ejército vencedor − ejército vencido).
- **Terminar turno** (botón o tecla `N`): juegan los demás países y avanza la semana.

### Ejemplo de uso y salida

<!-- PEGAR AQUI la salida REAL de la consola de una partida corta (la que imprimen
     los mensajes [IA] y [COMBATE]) y, si quieres, una captura en assets/captura.png -->

```text
<<PEGAR SALIDA REAL AQUI>>
```

## Benchmark

Compara el cálculo de la producción de recursos de todas las provincias de forma
secuencial contra la versión concurrente con 2, 4 y 8 hilos, usando `std::chrono`.
No requiere raylib ni archivos de entrada: genera sus propios datos de forma
determinista (semilla fija), así que los resultados son reproducibles.

```bash
make bench
```

Salida de ejemplo (equipo: <<CPU / núcleos / SO>>):

```text
<<PEGAR TABLA REAL DE TIEMPOS Y SPEEDUP AQUI>>
```

## Datos de entrada

Los archivos que necesita el juego están en `data/` y forman parte del repositorio:
`paises.txt`, `provincias.txt`, `nucleos.txt`, `conexiones.txt` y `geometria.txt`.
Se generaron a partir de `assets/mapaPrincipal.svg` con los scripts de `tools/mapas/`
(opcionales; ver `tools/mapas/README.md`).

## Estructura

```text
include/    encabezados (.h) con guardas de inclusión, una clase por archivo
src/        implementaciones (.cpp) por clase, organizadas por módulo
data/       archivos de entrada del mapa
assets/     mapa en SVG
third_party/raylib_shim/   tipos mínimos de raylib para compilar el benchmark sin raylib
tools/      scripts auxiliares para generar los datos del mapa
Makefile    make | make run | make bench | make clean
```
