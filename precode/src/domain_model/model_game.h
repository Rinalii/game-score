#pragma once

#include <memory>
#include <vector>
#include <unordered_map>

#include "model_env.h"

namespace model {
class Dog;

class GameSession {
    GameSession(const GameSession&) = delete;
    GameSession& operator=(const GameSession&) = delete;

public:
    explicit GameSession(std::shared_ptr<Map> map) : map_(map) {}

    std::shared_ptr<Map> GetMap() const;
    void AddDog(std::shared_ptr<Dog> dog);
    const std::vector<std::shared_ptr<Dog>> GetDogs();
    void UpdateDogsPosition(double dt);

private:
    std::shared_ptr<Map> map_;
    std::vector<std::weak_ptr<Dog>> dogs_;
};

class Game {
public:
    using Maps = std::vector<Map>;

    void AddMap(Map map);
    const Maps& GetMaps() const noexcept;
    std::shared_ptr<Map> FindMap(const Map::Id& id) const noexcept;
    std::shared_ptr<GameSession> GetGameSession(const Map::Id& id);
    std::shared_ptr<GameSession> GetGameSession(std::shared_ptr<Map> map);
    void PrintMaps() const;
    void UpdateGame(double dt);

private:
    using MapIdToIndex = std::unordered_map<Map::Id, size_t, util::TaggedHasher<Map::Id>>;

    MapIdToIndex map_id_to_index_;
    std::vector<Map> maps_;

    std::vector<std::shared_ptr<GameSession>> game_sessions_;
};

}