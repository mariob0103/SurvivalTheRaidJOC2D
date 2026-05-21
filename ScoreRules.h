#pragma once

#include "EnemyFactory.h"

class ScoreRules {
    ScoreRules() = default;

public:
    ScoreRules(const ScoreRules&) = delete;
    ScoreRules& operator=(const ScoreRules&) = delete;

    static ScoreRules& getInstance();

    int getScoreForEnemyType(EnemyFactory::EnemyType type) const;
};