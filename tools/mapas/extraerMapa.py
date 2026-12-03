
import xml.etree.ElementTree as ET

from pathlib import Path

RAIZ = Path(__file__).resolve().parents[2]  # carpeta del proyecto
SVG = RAIZ / "assets" / "mapaPrincipal.svg"
DATA = RAIZ / "data"

def extraerNucleos(raiz):
    cantidad = 0

    with open(DATA / "nucleos.txt", "w", encoding="utf-8") as archivo:
        for elemento in raiz.iter():

            identificador = elemento.get("id", "")

            if not identificador.startswith("N_"):
                continue

            partes = identificador.split("_")

            pais = partes[1]
            provincia = partes[2]

            x = float(elemento.get("cx"))
            y = float(elemento.get("cy"))

            capital = 0

            if "Capital" in partes:
                capital = 1

            archivo.write(f"{pais} {provincia} {x} {y} {capital}\n")

            cantidad += 1

    print(f"Nucleos extraidos: {cantidad}")

def obtenerCapa(raiz, nombre):
    etiqueta = "{http://www.inkscape.org/namespaces/inkscape}label"

    for elemento in raiz:
        if elemento.get(etiqueta) == nombre:
            return elemento

    raise ValueError(f"No se encontro la capa {nombre}")


def extraerPaises(raiz):
    capa = obtenerCapa(raiz, "Provincias")
    etiqueta = "{http://www.inkscape.org/namespaces/inkscape}label"
    cantidad = 0

    with open(DATA / "paises.txt", "w", encoding="utf-8") as archivo:

        for grupo in capa:
            pais = grupo.get(etiqueta)

            for elemento in grupo:
                identificador = elemento.get("id", "")

                if not identificador.startswith("PV_"):
                    continue

                estilo = elemento.get("style", "")

                for propiedad in estilo.split(";"):
                    if propiedad.startswith("fill:"):
                        color = propiedad.split(":")[1]
                        break
                else:
                    raise ValueError(f"No se encontro color para {pais}")

                archivo.write(f"{pais} {color}\n")
                cantidad += 1
                break

    print(f"Paises extraidos: {cantidad}")


def extraerProvincias(raiz):
    capa = obtenerCapa(raiz, "Provincias")
    etiqueta = "{http://www.inkscape.org/namespaces/inkscape}label"
    cantidad = 0

    with open(DATA / "provincias.txt", "w", encoding="utf-8") as archivo:

        for grupo in capa:
            pais = grupo.get(etiqueta)

            for elemento in grupo:
                identificador = elemento.get("id", "")

                if not identificador.startswith("PV_"):
                    continue

                provincia = identificador[3:]

                archivo.write(f"{pais} {provincia}\n")
                cantidad += 1

    print(f"Provincias extraidas: {cantidad}")

def main():
    arbol = ET.parse(SVG)
    raiz = arbol.getroot()

    extraerNucleos(raiz)
    extraerPaises(raiz)
    extraerProvincias(raiz)


if __name__ == "__main__":
    main()

