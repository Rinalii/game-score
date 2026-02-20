#pragma once

#include "../json_loader.h"
#include "../domain_model/model_game.h"

#include <boost/asio/io_context.hpp>

#include <utility>


namespace net = boost::asio;
namespace fs = std::filesystem;

using namespace std::literals;

class GameServer {
    GameServer() = delete;
    GameServer(const GameServer&) = delete;
    GameServer(GameServer&&) = delete;
    GameServer& operator=(const GameServer&) = delete;
    GameServer& operator=(GameServer&&) = delete;

public:
    GameServer(fs::path config) :
        game_{json_loader::LoadGame(config)} {
    }

    std::pair<std::shared_ptr<model::Player>, model::Token> JoinGame(std::shared_ptr<model::Map> map, const std::string& player_name){
        std::shared_ptr<model::GameSession> session = game_.GetGameSession(map);
        if (!session) {
            throw std::runtime_error("Failed to create game session.");
        }

        std::shared_ptr<model::Player> player = std::make_shared<model::Player>(player_name);
        player->AddAndPrepareGameSession(session, map, is_rand_spawn_);
        auto token = player_tokens_.AddPlayer(*player);

        return {player, token};
    }

    std::shared_ptr<const model::Player> FindPlayer(const model::Token& token) const {
        return player_tokens_.FindPlayer(token);
    }

    const std::unordered_map<model::Token, std::shared_ptr<model::Player>, model::TokenHasher>& GetTokenToPlayerMap() const noexcept {
        return player_tokens_.GetTokenToPlayerMap();
    }

    std::shared_ptr<model::Map> FindMap(const model::Map::Id& id) const noexcept {
        return game_.FindMap(id);
    }

    const std::vector<model::Map>& GetMaps() const noexcept {
        return game_.GetMaps();
    }

    void Tick(int tick) {
        int millisec_per_sec = 1000;
        game_.UpdateGame(static_cast<double>(tick)/millisec_per_sec);
    }
    void Tick(std::chrono::milliseconds delta) {
        int millisec_per_sec = 1000;
        game_.UpdateGame(static_cast<double>(delta.count())/millisec_per_sec);
    }

    void SetRandSpawn() {
        is_rand_spawn_ = true;
    }
    void SetAutoTick() {
        is_auto_tick_ = true;
    }
    bool IsAutoTick() const noexcept {return is_auto_tick_;}
    bool IsRandomSpawn() const noexcept {return is_auto_tick_;}

private:
    model::Game game_;
    model::PlayerTokens player_tokens_;

    bool is_rand_spawn_ = false;
    bool is_auto_tick_ = false;
};
