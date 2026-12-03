# Scripts de mapa (opcionales)

NO forman parte del juego y nada los ejecuta automaticamente.
Solo sirven para generar los .txt de `data/` a partir de `assets/mapaPrincipal.svg`
cuando quieras agregar o cambiar un mapa.

Ejecutalos a mano (o con las tareas "Python: ..." de VS Code):

    python tools/mapas/extraerMapa.py   # nucleos.txt, paises.txt, provincias.txt
    python tools/mapas/ExtraerGeo.py    # geometria.txt (requiere: pip install svgpathtools)

El juego solo lee los .txt ya generados en `data/`.
