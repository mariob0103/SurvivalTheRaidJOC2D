#pragma once

#include "EnemyFactory.h"
#include <string>

class EnemyStatsDatabase {
EnemyStatsDatabase() = default;

public:
    struct EnemyStats {
        float radius;
        float speed;
        int health;
        std::string texturePath;
    };
    // este oprita copierea singleton ca sa existe doar o instanta
    EnemyStatsDatabase(const EnemyStatsDatabase&) = delete;
    EnemyStatsDatabase& operator=(const EnemyStatsDatabase&) = delete;
    // returneaza instanta 
    static EnemyStatsDatabase& getInstance();

    EnemyStats getStats(EnemyFactory::EnemyType type) const;
};