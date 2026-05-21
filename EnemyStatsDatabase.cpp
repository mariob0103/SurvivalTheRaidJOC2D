#include "EnemyStatsDatabase.h"
// singleton pentru proprietatile inamicilor
// in functie de tipul lor
EnemyStatsDatabase& EnemyStatsDatabase::getInstance() {
    static EnemyStatsDatabase instance;
    return instance;
}

EnemyStatsDatabase::EnemyStats EnemyStatsDatabase::getStats(EnemyFactory::EnemyType type) const {
    switch (type) {
        case EnemyFactory::EnemyType::Basic:
            return EnemyStats{18.f, 120.f, 1, "assets/enemy_basic.png"};
        // textura la fiecare inamic, raza, viteza , viata
        case EnemyFactory::EnemyType::Fast:
            return EnemyStats{14.f, 190.f, 1, "assets/enemy_fast.png"};

        case EnemyFactory::EnemyType::Tank:
            return EnemyStats{28.f, 75.f, 3, "assets/enemy_tank.png"};

        default:
            return EnemyStats{18.f, 120.f, 1, "assets/enemy_basic.png"};
    }
}