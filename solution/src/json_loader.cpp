#include "json_loader.h"

#include <boost/json.hpp>
#include <fstream>

using namespace std::literals;

namespace json_loader {

std::string LoadJsonFileAsString(const std::filesystem::path& json_path) {
    std::ifstream json_file;
    json_file.open(json_path);

    if (!json_file.is_open()) {
        std::string error_message = "Failed to open file: "s + json_path.string();
        throw std::runtime_error(error_message);
    }

    std::stringstream buffer;
    buffer << json_file.rdbuf();
    json_file.close();

    return buffer.str();
}

void AddRoadsToMap(const boost::json::value& json_roads, model::Map& map) {
    for (auto& json_road : json_roads.as_array()) {
        const boost::json::object& json_road_obj = json_road.as_object();
        int x0 = static_cast<int>(json_road_obj.at(model_constants::X0).as_int64());
        int y0 = static_cast<int>(json_road_obj.at(model_constants::Y0).as_int64());

        if (json_road_obj.contains(model_constants::X1)) {
            int x1 = static_cast<int>(json_road_obj.at(model_constants::X1).as_int64());
            model::Road road{model::Road::HORIZONTAL, {x0, y0}, x1};
            map.AddRoad(road);
        } else {
            int y1 = static_cast<int>(json_road_obj.at(model_constants::Y1).as_int64());
            model::Road road{model::Road::VERTICAL, {x0, y0}, y1};
            map.AddRoad(road);
        }
    }
}

void AddBuildingsToMap(const boost::json::value& json_buildings, model::Map& map) {
    for (auto& json_building : json_buildings.as_array()) {
        const boost::json::object& json_building_obj = json_building.as_object();

        int x = static_cast<int>(json_building_obj.at(model_constants::X).as_int64());
        int y = static_cast<int>(json_building_obj.at(model_constants::Y).as_int64());
        int w = static_cast<int>(json_building_obj.at(model_constants::W).as_int64());
        int h = static_cast<int>(json_building_obj.at(model_constants::H).as_int64());
        model::Rectangle rect{{x, y}, {w, h}};
        model::Building building{rect};
        map.AddBuilding(building);
    }
}

void AddOfficesToMap(const boost::json::value& json_offices, model::Map& map) {
    for (auto& json_office : json_offices.as_array()) {
        const boost::json::object& json_office_obj = json_office.as_object();
        model::Office::Id id{json_office_obj.at("id").as_string().c_str()};
        int x = static_cast<int>(json_office_obj.at(model_constants::X).as_int64());
        int y = static_cast<int>(json_office_obj.at(model_constants::Y).as_int64());
        int dx = static_cast<int>(json_office_obj.at(model_constants::OFFSET_X).as_int64());
        int dy = static_cast<int>(json_office_obj.at(model_constants::OFFSET_Y).as_int64());
       
        model::Office office{id, {x, y}, {dx, dy}};
        map.AddOffice(office);
    }
}

void AddMapsToGame (const boost::json::value& json_maps, model::Game& game, double default_dog_speed) {

    for (auto& json_map : json_maps.as_array()) {
        const boost::json::object& json_map_obj = json_map.as_object();
        model::Map::Id id{json_map_obj.at("id").as_string().c_str()};
        model::Map map = model::Map{id, json_map_obj.at("name").as_string().c_str()};

        if (json_map_obj.contains("dogSpeed")) {
            map.SetDogSpeed(json_map_obj.at("dogSpeed").as_double());
        } else map.SetDogSpeed(default_dog_speed);


        AddRoadsToMap(json_map_obj.at("roads").as_array(), map);
        AddBuildingsToMap(json_map_obj.at("buildings").as_array(), map);
        AddOfficesToMap(json_map_obj.at("offices").as_array(), map);

        map.AddRoadIndexes();
       
        game.AddMap(map);
    }
}

model::Game LoadGame(const std::filesystem::path& json_path) {
    // Загрузить содержимое файла json_path, например, в виде строки
    // Распарсить строку как JSON, используя boost::json::parse
    // Загрузить модель игры из файла

    std::string json_as_string = LoadJsonFileAsString(json_path);
    boost::json::value parsed_json = boost::json::parse(json_as_string);

    model::Game game;

    double default_dog_speed = 1.;
    if (parsed_json.as_object().contains("defaultDogSpeed")) {
        default_dog_speed = parsed_json.as_object().at("defaultDogSpeed").as_double();
    }

    AddMapsToGame(parsed_json.as_object().at("maps").as_array(), game, default_dog_speed);
    return game;
}

}  // namespace json_loader
