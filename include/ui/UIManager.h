#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include "raylib.h"
#include "ui/Button.h"
#include "entities/Province.h"
#include "entities/Country.h"
#include <array>
using namespace std;
class UIManager {
private:
    float topBarHeight = 45;
    float bottomBarHeight = 70;

    Button buildButton;
    Button endTurnButton;

    void drawTopBar() const;
    void drawBottomBar() const;

    float rightPanelWidth = 280;

    int selectedProvinceId = -1;

    Rectangle getRightPanelBounds() const;

    void drawRightPanel(const Province& province,const Country& country) const;

public:
    UIManager();

    void update();
    void draw(const vector<Province>& provinces,const array<Country, 15>& countries) const;

    bool isMouseOverUI() const;

    void setSelectedProvinceId(int id);
};

#endif