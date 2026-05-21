#include "EnemyFactory.h"
#include "EnemyStatsDatabase.h"
#include "ScoreRules.h"

#include <cstdlib>
// Creeaza inamic de un anumit tip
// proprietatile inamic sunt luate din EnemyStatsDatabase
// punctajul din ScoreRules
Enemy EnemyFactory::createEnemy(EnemyType type, sf::Vector2f position) {
    EnemyStatsDatabase::EnemyStats stats =
        EnemyStatsDatabase::getInstance().getStats(type);

    return Enemy(
        position,
        stats.radius,
        stats.speed,
        stats.texturePath,
        stats.health,
        ScoreRules::getInstance().getScoreForEnemyType(type)
    );
}
// va alege random ce inamic creeaza
// basic cel mai des, rapid mai rar, iar tank cel mai rar
// sansele sunt 60% basic 25% fast si 15% tank
// folosesc rand pentru asta basic ia valori de la 0 la 59
// fast ia valori de la 60 la 84 si tank de la 85 la 99
Enemy EnemyFactory::createRandomEnemy(sf::Vector2f position) {
    int randomValue = std::rand() % MAX_RANDOM_VALUE;

    if (randomValue < BASIC_CHANCE) {
        return createEnemy(EnemyType::Basic, position);
    }

    if (randomValue < FAST_CHANCE) {
        return createEnemy(EnemyType::Fast, position);
    }

    return createEnemy(EnemyType::Tank, position);
}