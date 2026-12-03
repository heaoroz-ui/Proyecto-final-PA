#include <iostream>
#include <array>
#include <vector>
#include <memory>
#include <future>
#include <thread>
#include <algorithm>

#include "raylib.h"

#include "entities/Country.h"
#include "entities/Province.h"
#include "entities/Graph.h"
#include "entities/Resources.h"

#include "loaders/MapLoader.h"
#include "loaders/GraphLoader.h"

#include "rendering/MapRenderer.h"
#include "ui/UIManager.h"

#include "buildings/Farm.h"
#include "buildings/Mine.h"
#include "buildings/Factory.h"
#include "buildings/Workshop.h"

#include "controllers/GameController.h"
#include "managers/GameManager.h"

#include "algorithms/GraphAlgorithms.h"

using namespace std;


static Country* findCountry(array<Country, 15>& countries, int id) {

    for (Country& country : countries) {
        if (country.getId() == id) {
            return &country;
        }
    }

    return nullptr;
}



static void generateAllTriangles(vector<Province>& provinces) {

    unsigned n = max(1u, thread::hardware_concurrency());
    size_t chunk = (provinces.size() + n - 1) / n;

    vector<future<void>> tasks;

    for (size_t start = 0; start < provinces.size(); start += chunk) {

        size_t end = min(start + chunk, provinces.size());

        tasks.push_back(async(launch::async, [&provinces, start, end]() {
            for (size_t i = start; i < end; i++) {
                provinces[i].generateTriangles();
            }
        }));
    }

    for (auto& task : tasks) {
        task.get();
    }
}




static void initializeTestData(array<Country, 15>& countries,vector<Province>& provinces) {

    if (provinces.empty()) {
        return;
    }

    Province& province = provinces[0];

    Country* country = findCountry(countries, province.getOwnerId());

    if (country == nullptr) {
        return;
    }

    country->addResources(Resources(2000, 1000, 500, 500));

    province.addBuilding(make_unique<Farm>());
    province.addBuilding(make_unique<Mine>());
    province.addBuilding(make_unique<Factory>());
    province.addBuilding(make_unique<Workshop>());

    province.setUnits(UnitGroup(100, 5));

    cout << "\nDATOS DE PRUEBA" << endl;
    cout << "Provincia: " << province.getName() << endl;
    cout << "Pais: " << country->getName() << endl;
    cout << country->getResources() << endl;
    cout << province.getUnits() << endl;
    cout << "Edificios: " << province.getBuildings().size() << endl;
}



void testProvinceCopy(const Province& province) {

    if (province.getBuildings().empty()) {
        return;
    }

    Province copy(province);

    copy.updateBuildings();

    cout << "\nPRUEBA DE COPIA PROFUNDA" << endl;

    cout << "Edificio original: "
         << province.getBuildings()[0]->getWeeksRemaining() << endl;

    cout << "Edificio copiado: "
         << copy.getBuildings()[0]->getWeeksRemaining() << endl;

    cout << "Direccion original: "
         << province.getBuildings()[0].get() << endl;

    cout << "Direccion copia: "
         << copy.getBuildings()[0].get() << endl;
}


void testProvinceAssignment(const Province& province) {

    Province copy;

    copy = province;

    cout << "\nPRUEBA DE ASIGNACION" << endl;

    cout << "Provincia original: " << province.getName() << endl;
    cout << "Provincia copiada: " << copy.getName() << endl;

    cout << "Edificios originales: " << province.getBuildings().size() << endl;
    cout << "Edificios copiados: " << copy.getBuildings().size() << endl;
}



void runCopyTests(const vector<Province>& provinces,const Graph &g) {

    if (provinces.empty()) {
        return;
    }

    testProvinceCopy(provinces[0]);
    testProvinceAssignment(provinces[0]);
    cout << isConnected(g)<<"<-------------"<<endl;
}




static void loadGameData(array<Country, 15>& countries,vector<Province>& provinces,Graph& graph) {

    MapLoader::loadMap(countries, provinces);

    generateAllTriangles(provinces);

    GraphLoader::loadGraph(graph, provinces, "data/conexiones.txt");

    initializeTestData(countries, provinces);

    runCopyTests(provinces,graph);
}


static void runGame(array<Country, 15>& countries,vector<Province>& provinces,Graph& graph) {

    GameManager gameManager(countries, provinces, graph);

    InitWindow(1200, 800, "Europa 1914");
    SetTargetFPS(60);

    MapRenderer renderer(5.0f, {50.0f, 50.0f});
    UIManager ui;

    GameController controller(countries, provinces, gameManager, renderer, ui);

    while (!WindowShouldClose()) {

        controller.update();

        BeginDrawing();

        ClearBackground(Color{39, 61, 75, 255});

        renderer.drawProvinces(provinces, countries, controller.getSelectedProvinceId());
        renderer.drawBorders(provinces);
        renderer.drawConnections(provinces, graph);
        renderer.drawNuclei(provinces);

        controller.drawUI();

        EndDrawing();
    }

    CloseWindow();
}


int main() {

    array<Country, 15> countries;
    vector<Province> provinces;
    Graph graph(62);

    try {
        loadGameData(countries, provinces, graph);
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    runGame(countries, provinces, graph);

    return 0;
}
