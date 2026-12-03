#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <array>
#include <vector>
#include <memory>
#include "../entities/Country.h"
#include "../entities/Province.h"
#include "../entities/Graph.h"

using namespace std;
enum class GameState {
    NOT_STARTED,
    PLAYING,
    VICTORY,
    DEFEAT
};
class GameManager {
private:
    array<Country, 15>& countries;
    vector<Province>& provinces;
    const Graph& graph;

    int week;
    int playerCountryId;
    bool processingTurn;
    GameState state;

    void checkGameState();
    

    static constexpr int INCOME_PER_PROVINCE = 100;

    void generateIncome();
    void updateProvinces();
    void processAITurn(Country& country);

    void updateUnits();
    Province* findProvince(int id);

    bool resolveContest(Province& origin,Province& destination);
    Country* findCountry(int id);

    bool changeProvinceOwner(Province& province,int newOwnerId);
    

public:
    GameManager(array<Country, 15>& countries,vector<Province>& provinces,const Graph& graph);

    int getWeek() const;

    int countProvinces(int countryId) const;
    int calculateIncome(int countryId) const;

    void advanceWeek();

    void setPlayerCountryId(int countryId);
    int getPlayerCountryId() const;

    bool isProcessingTurn() const;

    void endTurn();
    GameState getState() const;
    bool isGameOver() const;

    bool constructBuilding(int provinceId,unique_ptr<Building> building);

    bool moveUnits(int originId, int destinationId);
    
};

#endif