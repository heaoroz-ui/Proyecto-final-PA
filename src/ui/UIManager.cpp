#include "ui/UIManager.h"
#include <string>
#include <iostream>

UIManager::UIManager(): buildButton({0, 0, 150, 40}, "Construir"),  endTurnButton({0, 0, 150, 40}, "Pasar turno"){
    buildButton.setEnabled(false);
}

void UIManager::update() {
    float width = GetScreenWidth();
    float height = GetScreenHeight();

    buildButton.setBounds({
        15,
        height - 55,
        150,
        40
    });

    endTurnButton.setBounds({
        width - 165,
        height - 55,
        150,
        40
    });

    if (buildButton.isClicked()) {
        cout << "Construir\n";
    }

    if (endTurnButton.isClicked()) {
        cout << "Pasar turno\n";
    }
}

void UIManager::drawTopBar() const {
    Color background = {30, 35, 42, 255};

    DrawRectangle(
        0,
        0,
        GetScreenWidth(),
        topBarHeight,
        background
    );

}

void UIManager::drawBottomBar() const {
    Color background = {30, 35, 42, 255};

    DrawRectangle(
        0,
        GetScreenHeight() - bottomBarHeight,
        GetScreenWidth(),
        bottomBarHeight,
        background
    );

    buildButton.draw();
    endTurnButton.draw();
}

void UIManager::draw(const vector<Province>& provinces,const array<Country, 15>& countries) const {
    drawTopBar();
    drawBottomBar();
    if (selectedProvinceId != -1) {

        for (const Province& province : provinces) {

            if (province.getId() == selectedProvinceId) {

                for (const Country& country : countries) {

                    if (country.getId() == province.getOwnerId()) {

                        drawRightPanel(province, country);
                        return;
                    }
                }
            }
        }
    }
}
bool UIManager::isMouseOverUI() const {

    Vector2 mouse = GetMousePosition();

    if (mouse.y < topBarHeight ||mouse.y >= GetScreenHeight() - bottomBarHeight) {

        return true;
    }

    if (selectedProvinceId != -1) {

        return CheckCollisionPointRec(mouse, getRightPanelBounds()
        );
    }

    return false;
}
Rectangle UIManager::getRightPanelBounds() const {
    return {
        GetScreenWidth() - rightPanelWidth,
        topBarHeight,
        rightPanelWidth,
        GetScreenHeight() - topBarHeight - bottomBarHeight
    };
}
void UIManager::setSelectedProvinceId(int id) {
    selectedProvinceId = id;
    buildButton.setEnabled(id != -1);
}
void UIManager::drawRightPanel(const Province& province,const Country& country)const {

    Rectangle panel = getRightPanelBounds();

    DrawRectangleRec(panel, Color{30, 35, 42, 255});

    int x = (int)panel.x + 15;
    int y = (int)panel.y + 15;

    // Informacion general

    DrawText(province.getName().c_str(), x, y, 24, RAYWHITE);

    y += 35;

    DrawText(country.getName().c_str(), x, y, 20, country.getColor());

    y += 30;

    DrawText(TextFormat("Moral: %.0f%%", province.getMorale()),x, y, 18, RAYWHITE);

    y += 30;

    // Recursos del pais

    DrawLine(x, y, x + 250, y, GRAY);

    y += 15;

    DrawText("Recursos del pais", x, y, 20, GOLD);

    y += 30;

    const Resources& resources = country.getResources();

    DrawText(TextFormat("Dinero: %d", resources.getMoney()), x, y, 18, RAYWHITE);

    y += 25;

    DrawText(TextFormat("Alimentos: %d", resources.getFood()), x, y, 18, RAYWHITE);

    y += 25;

    DrawText(TextFormat("Hierro: %d", resources.getIron()), x, y, 18, RAYWHITE);

    y += 25;

    DrawText(TextFormat("Industria: %d", resources.getIndustry()), x, y, 18, RAYWHITE);

    y += 35;

    // Unidades

    DrawLine(x, y, x + 250, y, GRAY);

    y += 15;

    DrawText("Unidades", x, y, 20, GOLD);

    y += 30;

    const UnitGroup& units = province.getUnits();

    DrawText(TextFormat("Basicas: %d", units.getBasicUnits()),x, y, 18, RAYWHITE
    );

    y += 25;

    DrawText(TextFormat("Especiales: %d", units.getSpecialUnits()),x, y, 18, RAYWHITE
    );

    y += 35;

    // Edificios

    DrawLine(x, y, x + 250, y, GRAY);

    y += 15;

    DrawText("Edificios", x, y, 20, GOLD);

    y += 30;

    if (province.getBuildings().empty()) {

        DrawText("Sin edificios", x, y, 18, LIGHTGRAY);

    } else {

        for (const auto& building : province.getBuildings()) {

            DrawText(TextFormat("%s | Nivel %d",building->getName().c_str(), building->getLevel()), x, y, 18, RAYWHITE);

            y += 22;

            if (building->isCompleted()) {

                DrawText("Completado", x, y, 15, GREEN);

            } else {
                DrawText(TextFormat("Semanas restantes: %d",building->getWeeksRemaining()),x, y, 15, ORANGE);
            }
            y += 30;
        }
    }

    DrawText(TextFormat("Basicas: %d", units.getBasicUnits()),x, y, 18, RAYWHITE);

    DrawText(TextFormat("Especiales: %d", units.getSpecialUnits()),x, y + 25, 18, RAYWHITE);
}