#include "rendering/MapRenderer.h"
#include <utility>
MapRenderer::MapRenderer(float scale, Vector2 offset): scale(scale), offset(offset) {}

Vector2 MapRenderer::worldToScreen(Vector2 point) const {
    return {point.x * scale + offset.x,point.y * scale + offset.y};
}

void MapRenderer::drawNuclei(const vector<Province>& provinces) const {

    for (const Province& province : provinces) {

        auto center = province.getCenter();

        Vector2 position = worldToScreen({center.x,center.y});
        if(province.isCapital()){
            DrawRectangleV({position.x - 4, position.y - 4},{8,8},BLACK);//Si se ajusta el tamaño hay que ajustar la posicion
        }else{
            DrawCircleV(position, 4, BLACK);
        }
        
    }
}
void MapRenderer::drawBorder(const vector<vector<Vector2>>& borders)const{
    for (const auto& polygon : borders) {

        if (polygon.size() < 2) continue;

        for (size_t i = 0; i < polygon.size(); i++) {

            Vector2 a = worldToScreen(polygon[i]);

            Vector2 b = worldToScreen(polygon[(i + 1) % polygon.size()]);//El modulo para que se cierre

            DrawLineV(a, b, BLACK);
        }
    }    
}
void MapRenderer::drawBorders(const vector<Province>& provinces) const{
    for(const auto& province : provinces){
        drawBorder(province.getPolygons());
    }
}
Color MapRenderer::getCountryColor(int ownerId,const array<Country, 15>& countries) const {
    for (const Country& country : countries) {
        if (country.getId() == ownerId) {
            return country.getColor();
        }
    }

    return GRAY;
}
void MapRenderer::drawPolygon(const vector<Vector2>& polygon,Color color) const{

}
void MapRenderer::drawProvinces(const vector<Province>& provinces,const array<Country, 15>& countries,int selectedProvinceId) const {
    for (const Province& province : provinces) {

        Color color = getCountryColor(province.getOwnerId(), countries);
        if (province.getId() == selectedProvinceId) {
            color = ColorBrightness(color, 0.35f);
        }

        for (const Triangle& triangle : province.getTriangles()) {

            DrawTriangle(
                worldToScreen(triangle.a),
                worldToScreen(triangle.b),
                worldToScreen(triangle.c),
                color
            );
        }
    }
}

Vector2 MapRenderer::screenToWorld(Vector2 point) const {
    return {
        (point.x - offset.x) / scale,
        (point.y - offset.y) / scale
    };
}
int MapRenderer::selectProvince(const vector<Province>& provinces) const {

    Vector2 mouse = screenToWorld(GetMousePosition());

    for (const Province& province : provinces) {

        if (province.containsPoint(mouse)) {
             
            return province.getId();
        }
    }
    

    return -1;
}

void MapRenderer::drawConnections(const vector<Province>& provinces,const Graph& graph
) const {

    for (int i = 0; i < graph.getVertexCount(); i++) {

        Vector2 start = provinces[i].getCenter();

        start = {
            start.x * scale + offset.x,
            start.y * scale + offset.y
        };

        for (const Edge& edge : graph.getNeighbors(i)) {

            int destination = edge.getDestinationId();

            if (destination <= i)
                continue;

            Vector2 end = provinces[destination].getCenter();

            end = {
                end.x * scale + offset.x,
                end.y * scale + offset.y
            };

            DrawLineEx(start, end, 4.0f, BLACK);
            DrawLineEx(start, end, 2.0f, YELLOW);
        }
    }
}
