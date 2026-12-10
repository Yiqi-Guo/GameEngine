#pragma once
#include "EventHandler.h"
#include "ReplayManager.h"
#include "GameState.h"
#include "GameWorld.h"
#include "PlayReplayEvent.h"
#include <iostream>

class PlayReplayEventHandler : public EventHandler {
private:
    ReplayManager& replayManager;
    GameState& gameState;
    size_t currentReplayIndex;
    bool isReplaying;
    double replayStartTime;

public:
    PlayReplayEventHandler(ReplayManager& manager, GameState& gs)
        : replayManager(manager),
        gameState(gs),
        currentReplayIndex(0),
        isReplaying(false),
        replayStartTime(0) {}

    void onEvent(std::shared_ptr<Event> event) override {

        std::cout << "PlayReplayEventHandler::onEvent called" << std::endl;
        replayManager.startReplay();
    }

    bool isInReplay() const { return isReplaying; }

    void update() {
        if (!isReplaying) return;

        auto& gameStates = replayManager.getGameStates();
        if (currentReplayIndex >= gameStates.size()) {
            isReplaying = false;
            std::cout << "Replay finished" << std::endl;
            return;
        }

        // Apply the current state
        applyGameState(gameStates[currentReplayIndex].second);
        currentReplayIndex++;
    }

private:
    void applyGameState(const std::unordered_map<std::string, std::tuple<size_t, double, double>>& state) {
        for (const auto& pair : state) {
            const std::string& name = pair.first;
            const auto& data = pair.second;

            if (auto* sprite = gameState.getGameWorld().getObjectByName(name)) {
                sprite->getPosition()->setX(std::get<1>(data));
                sprite->getPosition()->setY(std::get<2>(data));
            }
        }
    }
};