#include "model_game.h"

#include <iostream>

using namespace std::literals;

namespace model {

std::shared_ptr<Map> GameSession::GetMap() const {
    return map_;
}

void GameSession::AddDog(std::shared_ptr<Dog> dog) {
    dogs_.emplace_back(dog);
}

const std::vector<std::shared_ptr<Dog>> GameSession::GetDogs(){
    std::vector<std::shared_ptr<Dog>> result;
    result.reserve(dogs_.size());

    auto it = dogs_.begin();
    while (it != dogs_.end()) {
        if (it->expired()) {
            it = dogs_.erase(it);
        } else {
            result.push_back(it->lock());
            ++it;
        }
    }
    return result;
}

void GameSession::UpdateDogsPosition(double dt) {
    const auto& map = GetMap();
    for (auto dog : GetDogs()) {
        PointDouble curr_pos = dog->GetPosition();
        Point curr_pos_int = curr_pos.Round();

        std::vector<Road> roads_at_point = map->GetRoadsByPosition(curr_pos_int);

        PointDouble speed = dog->GetSpeed();
        PointDouble next_pos = curr_pos + PointDouble{speed.x * dt, speed.y * dt};

        PointDouble max_possible_pos = curr_pos;

        bool is_stop = true;

        for(const auto& road : roads_at_point) {
            if(road.IsOnArea(next_pos)) {
                is_stop = false;
                max_possible_pos = next_pos;
                break;
            } else {
                PointDouble tmp_max_possible = road.GetMaxPossiblePosition(next_pos);
                double dist = curr_pos.Distance(max_possible_pos);
                double tmp_dist = curr_pos.Distance(tmp_max_possible);
                if(dist < tmp_dist) {
                    max_possible_pos = tmp_max_possible;
                }
            }
        }
        if(!is_stop) {
            dog->SetPosition(next_pos);
        } else {
            dog->SetPosition(max_possible_pos);
            dog->Stop();
        }
    }
}

void Game::AddMap(Map map) {
    const size_t index = maps_.size();
    if (auto [it, inserted] = map_id_to_index_.emplace(map.GetId(), index); !inserted) {
        throw std::invalid_argument("Map with id "s + *map.GetId() + " already exists"s);
    } else {
        try {
            maps_.emplace_back(std::move(map));
        } catch (...) {
            map_id_to_index_.erase(it);
            throw;
        }
    }
}

const Game::Maps& Game::GetMaps() const noexcept {
    return maps_;
}

std::shared_ptr<Map> Game::FindMap(const Map::Id& id) const noexcept  {
    if (auto it = map_id_to_index_.find(id); it != map_id_to_index_.end()) {
        return std::make_shared<Map>(maps_.at(it->second));
    }
    return nullptr;
}

std::shared_ptr<GameSession> Game::GetGameSession(const Map::Id& id) {
    auto map = FindMap(id);
    return GetGameSession(map);
}

std::shared_ptr<GameSession> Game::GetGameSession(std::shared_ptr<Map> map) {
    if (map == nullptr) {
        throw std::invalid_argument("Map doesn't exist");
    }
    const auto& id = map->GetId();

    auto it = std::find_if(game_sessions_.begin(), game_sessions_.end(),
                            [&id](const std::shared_ptr<GameSession>& session) {
                                return session->GetMap()->GetId() == id;
                            });
    
    if (it != game_sessions_.end()) {
        return *it;
    }

    auto game_session = std::make_shared<GameSession>(map);
    game_sessions_.push_back(game_session);

    return game_session;
}

void Game::PrintMaps() const {
    for (Map map : maps_) {
        std::cout << "Map: " << map.GetName() << std::endl;
        for (auto road : map.GetRoads()) {
            std::cout << "{" << road.GetStart().x << ", " << road.GetStart().y << "} - {" << road.GetEnd().x << ", " << road.GetEnd().y << "}" << std::endl;
        }
        std::cout << std::endl;
    }
}

void Game::UpdateGame(double dt) {
    for(auto& game_session : game_sessions_) {
        game_session->UpdateDogsPosition(dt);
    }
}

}