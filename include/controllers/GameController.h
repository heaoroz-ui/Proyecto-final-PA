#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include <array>
#include <vector>
#include <string>

#include "../entities/Country.h"
#include "../entities/Province.h"
#include "../managers/GameManager.h"
#include "../rendering/MapRenderer.h"
#include "../ui/UIManager.h"

using namespace std;


class GameController {
private:

    array<Country, 15>& countries;
    vector<Province>& provinces;

    GameManager& gameManager;
    MapRenderer& renderer;
    UIManager& ui;

    int selectedProvinceId;

    bool constructionMenuOpen;

    string notification;

    bool selectingDestination = false;
    int originProvinceId = -1;
    int destinationProvinceId = -1;
    Rectangle moveButton;

    // Botones

    Rectangle chooseCountryButton;
    Rectangle buildButton;
    Rectangle farmButton;
    Rectangle mineButton;
    Rectangle factoryButton;
    Rectangle workshopButton;
    Rectangle endTurnButton;

    // Metodos auxiliares

    Country* findCountry(int id);
    Province* findProvince(int id);

    void updateButtons();

    bool buttonPressed(Rectangle rect,bool enabled = true) const;

    void drawButton(Rectangle rect, const char* text,bool enabled = true) const;

    bool isMouseOverButtons() const;

    bool canBuild();
    bool canEndTurn() const;

    // Procesamiento de acciones

    void handleProvinceSelection();
    void handleCountrySelection();
    void handleConstruction();
    void handleEndTurn();

    // Renderizado

    void drawGameInfo();
    void drawConstructionMenu();
    void drawGameOver();


    
    bool canMove();
    void handleMovement();
    void drawMovementButton();
public:

    GameController(
        array<Country, 15>& countries,
        vector<Province>& provinces,
        GameManager& gameManager,
        MapRenderer& renderer,
        UIManager& ui
    );

    int getSelectedProvinceId() const;

    void update();
    void drawUI();
};

#endif