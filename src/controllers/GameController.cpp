#include "controllers/GameController.h"

#include <iostream>
#include <memory>

#include "buildings/Building.h"
#include "buildings/Farm.h"
#include "buildings/Mine.h"
#include "buildings/Factory.h"
#include "buildings/Workshop.h"

GameController::GameController(array<Country, 15>& countries,vector<Province>& provinces,GameManager& gameManager,MapRenderer& renderer,UIManager& ui)
    : countries(countries),
      provinces(provinces),
      gameManager(gameManager),
      renderer(renderer),
      ui(ui),
      selectedProvinceId(-1),
      constructionMenuOpen(false) {

    updateButtons();
}


int GameController::getSelectedProvinceId() const {

    return selectedProvinceId;
}


Country* GameController::findCountry(int id) {

    for (Country& country : countries) {

        if (country.getId() == id) {
            return &country;
        }
    }

    return nullptr;
}


Province* GameController::findProvince(int id) {

    for (Province& province : provinces) {

        if (province.getId() == id) {
            return &province;
        }
    }

    return nullptr;
}

void GameController::updateButtons() {

    float panelX = GetScreenWidth() - 280.0f;

    chooseCountryButton = {panelX, 490, 260, 35};

    buildButton = {panelX, 700, 260, 35};

    farmButton = {panelX, 535, 260, 35};

    mineButton = {panelX, 575, 260, 35};

    factoryButton = {panelX, 615, 260, 35};

    workshopButton = {panelX, 655, 260, 35};

    endTurnButton = {15, GetScreenHeight() - 55.0f,180, 40};

    moveButton = {panelX, 665, 260, 35};
}


bool GameController::buttonPressed(Rectangle rect,bool enabled) const {
    return enabled &&CheckCollisionPointRec(GetMousePosition(), rect) &&   IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}


void GameController::drawButton(Rectangle rect,const char* text,bool enabled) const {

    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

    Color color;

    if (!enabled) {
        color = GRAY;
    }
    else if (hovered) {
        color = DARKGREEN;
    }
    else {
        color = GREEN;
    }

    DrawRectangleRec(rect, color);

    DrawRectangleLinesEx(rect, 1, BLACK);

    int fontSize = 18;

    DrawText(
        text,
        rect.x +
        (rect.width - MeasureText(text, fontSize)) / 2,
        rect.y + (rect.height - fontSize) / 2,
        fontSize,
        WHITE
    );
}


bool GameController::isMouseOverButtons() const {

    Vector2 mouse = GetMousePosition();

    if (CheckCollisionPointRec(mouse, endTurnButton) ||
        CheckCollisionPointRec(mouse, buildButton) ||
        CheckCollisionPointRec(mouse, moveButton)) {

        return true;
    }

    if (constructionMenuOpen) {

        return
            CheckCollisionPointRec(mouse, farmButton) ||
            CheckCollisionPointRec(mouse, mineButton) ||
            CheckCollisionPointRec(mouse, factoryButton) ||
            CheckCollisionPointRec(mouse, workshopButton);
    }

    return false;
}

bool GameController::canBuild() {

    Province* province = findProvince(selectedProvinceId);

    return province != nullptr &&gameManager.getState() == GameState::PLAYING &&province->getOwnerId() ==gameManager.getPlayerCountryId() &&
                       !gameManager.isProcessingTurn();
}


bool GameController::canEndTurn() const {
    return gameManager.getState() == GameState::PLAYING &&  !gameManager.isProcessingTurn();
}

void GameController::handleProvinceSelection() {

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||ui.isMouseOverUI() ||isMouseOverButtons() ||gameManager.isGameOver()) {
        return;
    }

    int clickedId = renderer.selectProvince(provinces);

    if (selectingDestination) {

        if (clickedId == -1 ||
            clickedId == originProvinceId) {
            return;
        }

        destinationProvinceId = clickedId;

        Province* destination = findProvince(destinationProvinceId);
        int ownerBefore = destination ? destination->getOwnerId() : -1;

        bool success = gameManager.moveUnits(originProvinceId,destinationProvinceId);

        if (!success) {
            notification = "Accion rechazada";
        }
        else if (destination && destination->getOwnerId() != ownerBefore) {
            notification = "Provincia conquistada";
        }
        else if (ownerBefore != gameManager.getPlayerCountryId()) {
            notification = "Ataque repelido";
        }
        else {
            notification = "Traslado completado";
        }

        selectingDestination = false;

        originProvinceId = -1;
        destinationProvinceId = -1;

        return;
    }

    selectedProvinceId = clickedId;

    ui.setSelectedProvinceId(selectedProvinceId);

    constructionMenuOpen = false;
}


void GameController::handleCountrySelection() {

    Province* province = findProvince(selectedProvinceId);

    if (province && gameManager.getState() == GameState::NOT_STARTED) {

        if (buttonPressed(chooseCountryButton)) {

            gameManager.setPlayerCountryId(province->getOwnerId());

            notification = "Partida iniciada";
        }
    }
}
void GameController::handleConstruction() {

    if (!canBuild()) {
        constructionMenuOpen = false;
        return;
    }

    if (buttonPressed(buildButton)) {
        constructionMenuOpen =!constructionMenuOpen;
    }

    if (!constructionMenuOpen) {
        return;
    }

    unique_ptr<Building> building;

    if (buttonPressed(farmButton)) {

        building = make_unique<Farm>();

    } else if (buttonPressed(mineButton)) {

        building = make_unique<Mine>();

    } else if (buttonPressed(factoryButton)) {

        building = make_unique<Factory>();

    } else if (buttonPressed(workshopButton)) {

        building = make_unique<Workshop>();
    }

    if (!building) {
        return;
    }

    try {

        bool success = gameManager.constructBuilding(selectedProvinceId,move(building));

        notification = success? "Edificio construido": "Construccion rechazada";

        constructionMenuOpen = false;

    } catch (const exception& e) {

        notification = e.what();

        cerr << e.what() << endl;
    }
}

void GameController::handleEndTurn() {

    if (!canEndTurn()) {
        return;
    }

    if (!IsKeyPressed(KEY_N) &&!buttonPressed(endTurnButton)) {
        return;
    }

    try {

        gameManager.endTurn();

        constructionMenuOpen = false;

        notification = "Nueva semana";

        cout << "\nSEMANA "
             << gameManager.getWeek()
             << endl;

        for (const Country& country : countries) {

            cout << country.getName()
                 << " | Ingreso semanal: "
                 << gameManager.calculateIncome(
                        country.getId()
                    )
                 << " | "
                 << country.getResources()
                 << endl;
        }

    } catch (const exception& e) {

        notification = e.what();

        cerr << e.what() << endl;
    }
}
void GameController::handleMovement() {
    

    if (!buttonPressed(moveButton,selectingDestination || canMove())) {
        return;
    }
    cout << "[DEBUG] Boton de traslado pulsado" << endl;
    if (selectingDestination) {

        selectingDestination = false;

        originProvinceId = -1;
        destinationProvinceId = -1;

        notification = "Seleccion cancelada";

        return;
    }

    originProvinceId = selectedProvinceId;

    destinationProvinceId = -1;

    selectingDestination = true;

    constructionMenuOpen = false;

    notification = "Selecciona el destino";
}
void GameController::update() {

    ui.update();

    updateButtons();

    if (gameManager.isGameOver()) {
        return;
    }

    handleProvinceSelection();

    if (gameManager.getState() ==GameState::NOT_STARTED) {
        handleCountrySelection();
        return;
    }

    handleConstruction();
    handleMovement();
    handleEndTurn();
}


void GameController::drawGameInfo() {

    DrawText(TextFormat("Semana %d",gameManager.getWeek()),15, 15, 25, RAYWHITE);

    Country* playerCountry = findCountry(gameManager.getPlayerCountryId());

    if (playerCountry) {

        DrawText(playerCountry->getName().c_str(),15, 45, 20, RAYWHITE);

        DrawText(TextFormat("Ingreso semanal: %d",gameManager.calculateIncome(playerCountry->getId())),15, 70, 18, RAYWHITE);
    }

    DrawText(
        notification.c_str(),
        215,
        GetScreenHeight() - 40,
        18,
        RAYWHITE
    );
}

void GameController::drawConstructionMenu() {

    Province* province = findProvince(selectedProvinceId);

    if (!province) {
        return;
    }

    if (gameManager.getState() ==GameState::NOT_STARTED) {

        drawButton(chooseCountryButton,"Elegir este pais");

        return;
    }

    if (gameManager.getState() !=GameState::PLAYING) {

        return;
    }

    drawButton(
        buildButton,
        constructionMenuOpen
            ? "Cerrar construccion"
            : "Construir edificio",
        canBuild()
    );

    if (constructionMenuOpen && canBuild()) {

        drawButton(farmButton, "Farm");

        drawButton(mineButton, "Mine");

        drawButton(factoryButton, "Factory");

        drawButton(workshopButton, "Workshop");
    }
}

void GameController::drawGameOver() {

    if (!gameManager.isGameOver()) {
        return;
    }

    DrawRectangle(
        0, 0,
        GetScreenWidth(),
        GetScreenHeight(),
        Fade(BLACK, 0.8f)
    );

    const char* message =
        gameManager.getState() == GameState::VICTORY
        ? "VICTORIA"
        : "DERROTA";

    int fontSize = 60;

    DrawText(
        message,
        (GetScreenWidth() -
         MeasureText(message, fontSize)) / 2,
        GetScreenHeight() / 2 - fontSize / 2,
        fontSize,
        WHITE
    );
}
void GameController::drawMovementButton() {

    if (selectedProvinceId == -1 ||
        gameManager.getState() != GameState::PLAYING) {

        return;
    }

    drawButton(moveButton,selectingDestination    ? "Cancelar seleccion"    : "Trasladar unidades",selectingDestination || canMove());
}
void GameController::drawUI() {

    ui.draw(provinces, countries);

    drawGameInfo();

    drawConstructionMenu();

    drawMovementButton();

    drawButton(
        endTurnButton,
        "Terminar turno (N)",
        canEndTurn()
    );

    drawGameOver();
}

bool GameController::canMove() {
    Province* province = findProvince(selectedProvinceId);

    return canBuild() &&  province != nullptr && !province->getUnits().isEmpty();
}