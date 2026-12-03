#include "managers/GameManager.h"
#include <cstdlib>
#include <iostream>

GameManager::GameManager(array<Country, 15>& countries,vector<Province>& provinces,const Graph& graph): countries(countries), provinces(provinces), graph(graph), week(1),
                        playerCountryId(-1),processingTurn(false),state(GameState::NOT_STARTED) {}

int GameManager::getWeek() const {
    return week;
}

int GameManager::countProvinces(int countryId) const {
    int count = 0;

    for (const Province& province : provinces) {
        if (province.getOwnerId() == countryId) {
            count++;
        }
    }

    return count;
}

int GameManager::calculateIncome(int countryId) const {

    int income = countProvinces(countryId) * INCOME_PER_PROVINCE;

    for (const Province& province : provinces) {

        if (province.getOwnerId() == countryId) {

            Resources production = province.getProduction();

            income += production.getMoney();
        }
    }

    return income;
}

void GameManager::generateIncome() {

    for (Country& country : countries) {

        int income = countProvinces(country.getId()) * INCOME_PER_PROVINCE;

        country.addResources(Resources(income, 0, 0, 0));
    }
}
Province* GameManager::findProvince(int id) {

    for (Province& province : provinces) {

        if (province.getId() == id) {
            return &province;
        }
    }

    return nullptr;
}

void GameManager::advanceWeek() {
    generateIncome();
    updateProvinces();
    updateUnits();
    week++;
}

void GameManager::updateProvinces() {

    for (Province& province : provinces) {

        province.updateBuildings();

        Resources production = province.getProduction();

        for (Country& country : countries) {

            if (country.getId() == province.getOwnerId()) {

                country.addResources(production);

                break;
            }
        }
    }
}

void GameManager::setPlayerCountryId(int countryId) {
    playerCountryId = countryId;
    state = GameState::PLAYING;
}

int GameManager::getPlayerCountryId() const {
    return playerCountryId;
}

bool GameManager::isProcessingTurn() const {
    return processingTurn;
}

void GameManager::endTurn() {
    if (processingTurn ||
        state != GameState::PLAYING) {
        return;
    }

    processingTurn = true;

    for (Country& country : countries) {
        if (country.getId() != playerCountryId) {
            processAITurn(country);
        }
    }

    advanceWeek();

    checkGameState();

    processingTurn = false;
}

void GameManager::processAITurn(Country& country) {

    vector<int> ownedProvinces;

    for (int i = 0; i < provinces.size(); i++) {

        if (provinces[i].getOwnerId()== country.getId()) {
            ownedProvinces.push_back(i);
        }
    }

    if (ownedProvinces.empty()) {
        return;
    }

    int index = rand() % ownedProvinces.size();

    Province& selectedProvince =provinces[ownedProvinces[index]];

    cout << "[IA] " << country.getName()
         << " selecciono "
         << selectedProvince.getName()
         << endl;
    UnitGroup units = selectedProvince.getUnits();
    UnitGroup more(100,100);
    units += more;

    selectedProvince.setUnits(units);
    
}

GameState GameManager::getState() const {
    return state;
}

bool GameManager::isGameOver() const {
    return state == GameState::VICTORY || state == GameState::DEFEAT;
}
void GameManager::checkGameState() {
    if (state != GameState::PLAYING) {
        return;
    }

    int owned = countProvinces(playerCountryId);

    if (owned == 0) {
        state = GameState::DEFEAT;
    }
    else if (owned == static_cast<int>(provinces.size())) {
        state = GameState::VICTORY;
    }
}
bool GameManager::constructBuilding(int provinceId,unique_ptr<Building> building) {
    if (state != GameState::PLAYING ||processingTurn || !building) {
        return false;
    }

    Province* province = nullptr;
    Country* country = nullptr;

    for (Province& p : provinces) {
        if (p.getId() == provinceId) {
            province = &p;
            break;
        }
    }

    if (!province ||province->getOwnerId() != playerCountryId) {
        return false;
    }

    for (Country& c : countries) {
        if (c.getId() == playerCountryId) {
            country = &c;
            break;
        }
    }

    if (!country) {
        return false;
    }

    Resources cost = building->getCost();

    if (!country->canAfford(cost)) {
        return false;
    }

    province->addBuilding(move(building));

    country->spendResources(cost);
    return true;
}

void GameManager::updateUnits() {

    for (Province& province : provinces) {

        UnitGroup units = province.getUnits();
        if (!province.getUnitProduction().isEmpty()) {

        }

        units += province.getUnitProduction();

        province.setUnits(units);
    }
}
void transferUnits(Province& origin, Province& destination) {

    if (origin.getId() == destination.getId()) {
        return;
    }

    if (origin.getOwnerId() != destination.getOwnerId()) {
        return;
    }

    UnitGroup units = destination.getUnits()+ origin.getUnits();

    destination.setUnits(units);

    origin.setUnits(UnitGroup(0, 0));
}
bool GameManager::moveUnits(int originId,int destinationId) {

    if (state != GameState::PLAYING ||processingTurn ||originId == destinationId) {
        return false;
    }

    Province* origin = findProvince(originId);
    Province* destination = findProvince(destinationId);

    if (!origin || !destination) {
        return false;
    }

    if (origin->getOwnerId() != playerCountryId) {
        return false;
    }

    if (origin->getUnits().isEmpty()) {
        return false;
    }

    if (origin->getOwnerId() ==destination->getOwnerId()) {

        destination->setUnits(destination->getUnits() + origin->getUnits());

        origin->setUnits(UnitGroup(0, 0));

        return true;
    }

    // Pendiente: resolver disputa del tablero.

    return resolveContest(*origin, *destination);
}

Country* GameManager::findCountry(int id) {

    for (Country& country : countries) {

        if (country.getId() == id) {
            return &country;
        }
    }

    return nullptr;
}
bool GameManager::changeProvinceOwner(
    Province& province,
    int newOwnerId
) {
    int oldOwnerId = province.getOwnerId();

    if (oldOwnerId == newOwnerId) {
        return false;
    }

    Country* oldOwner = findCountry(oldOwnerId);
    Country* newOwner = findCountry(newOwnerId);

    if (!oldOwner || !newOwner) {
        return false;
    }

    newOwner->addProvince(province.getId());

    oldOwner->removeProvince(province.getId());

    province.setOwnerId(newOwnerId);

    checkGameState();

    return true;
}
// Ejercito sobreviviente del bando ganador: (puntaje ganador - puntaje perdedor).
// Las bajas se reparten proporcionalmente entre unidades basicas y especiales.
static UnitGroup survivingArmy(const UnitGroup& winner, const UnitGroup& loser) {

    int winnerScore = winner.getScore();
    int remaining = winnerScore - loser.getScore();

    if (winnerScore <= 0 || remaining <= 0) {
        return UnitGroup(0, 0);
    }

    double factor = static_cast<double>(remaining) / winnerScore;

    int basic = static_cast<int>(winner.getBasicUnits() * factor);
    int special = static_cast<int>(winner.getSpecialUnits() * factor);

    return UnitGroup(basic, special);
}

bool GameManager::resolveContest(Province& origin,Province& destination) {

    // Solo se puede atacar a una provincia conectada en el grafo
    if (!graph.hasEdge(origin.getId(), destination.getId())) {
        return false;
    }

    UnitGroup attackers = origin.getUnits();
    UnitGroup defenders = destination.getUnits();

    if (attackers.isEmpty()) {
        return false;
    }

    int attackScore = attackers.getScore();
    int defenseScore = defenders.getScore();

    // El atacante necesita estrictamente mas puntaje (en empate gana el defensor)
    if (attackScore > defenseScore) {

        // Ejercito restante = vencedor - vencido
        UnitGroup survivors = survivingArmy(attackers, defenders);

        // Garantiza al menos una unidad para ocupar la provincia
        if (survivors.isEmpty()) {
            survivors = UnitGroup(1, 0);
        }

        if (!changeProvinceOwner(destination, origin.getOwnerId())) {
            return false;
        }

        destination.setUnits(survivors);
        origin.setUnits(UnitGroup(0, 0));

        cout << "[COMBATE] " << destination.getName()
             << " fue conquistada. Ejercito restante: "
             << survivors << endl;
    }
    else {

        // Ataque fallido: el atacante pierde todo su ejercito
        // y el defensor conserva lo que sobrevive (vencedor - vencido)
        destination.setUnits(survivingArmy(defenders, attackers));
        origin.setUnits(UnitGroup(0, 0));

        cout << "[COMBATE] Ataque a " << destination.getName()
             << " repelido." << endl;
    }

    return true;
}