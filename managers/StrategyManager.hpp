#pragma once
#include "../strategies/SequentialPlayStrategy.hpp"
#include "../strategies/CustomQueueStrategy.hpp"
#include "../strategies/RandomPlayStrategy.hpp"
#include "../enums/PlayStrategyType.hpp"

using namespace std;

class StrategyManager {
private:
    static StrategyManager* instance;
    SequentialPlayStrategy* sequentialStrategy;
    RandomPlayStrategy* randomStrategy;
    CustomQueueStrategy* customQueueStrategy;

    StrategyManager() {
        sequentialStrategy = new SequentialPlayStrategy();
        randomStrategy = new RandomPlayStrategy();
        customQueueStrategy = new CustomQueueStrategy();
    }
public:
    static StrategyManager* getInstance() {
        if (!instance) {
            instance = new StrategyManager();
        }
        return instance;
    }
    PlayStrategy* getStrategy(PlayStrategyType type) {
        switch (type) {
            case PlayStrategyType::SEQUENTIAL:
                return sequentialStrategy;
            case PlayStrategyType::RANDOM:
                return randomStrategy;
            case PlayStrategyType::CUSTOM_QUEUE:
                return customQueueStrategy;
        }
        throw runtime_error("Invalid play strategy type.");
    }
};

StrategyManager* StrategyManager::instance = nullptr;