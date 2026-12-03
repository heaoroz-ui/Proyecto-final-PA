
import xml.etree.ElementTree as ET
from svgpathtools import parse_path
from math import ceil


from pathlib import Path

RAIZ = Path(__file__).resolve().parents[2]  # carpeta del proyecto
SVG = RAIZ / "assets" / "mapaPrincipal.svg"
DATA = RAIZ / "data"

def extraerVertices(contorno):
    vertices = []

    for segmento in contorno:

        if segmento.__class__.__name__ == "Line":
            cantidad = 1
        else:
            cantidad = max(2, ceil(segmento.length() / 0.15))

        for i in range(cantidad):
            t = i / cantidad
            punto = segmento.point(t)

            x = punto.real
            y = punto.imag

            vertices.append((x, y))

    return vertices


def extraerGeometria(raiz):
    cantidadProvincias = 0
    cantidadVertices = 0

    with open(DATA / "geometria.txt", "w", encoding="utf-8") as archivo:

        for elemento in raiz.iter():

            identificador = elemento.get("id", "")

            if not identificador.startswith("PV_"):
                continue

            provincia = identificador[3:]
            geometria = parse_path(elemento.get("d"))
            contornos = geometria.continuous_subpaths()

            archivo.write(f"{provincia} {len(contornos)}\n")

            for contorno in contornos:
                vertices = extraerVertices(contorno)

                archivo.write(f"{len(vertices)}\n")

                for x, y in vertices:
                    archivo.write(f"{x:.6f} {y:.6f}\n")

                cantidadVertices += len(vertices)

            cantidadProvincias += 1

    print(f"Provincias procesadas: {cantidadProvincias}")
    print(f"Vertices extraidos: {cantidadVertices}")


def main():
    arbol = ET.parse(SVG)
    raiz = arbol.getroot()

    extraerGeometria(raiz)


if __name__ == "__main__":
    main()
