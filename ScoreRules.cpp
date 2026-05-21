#include "ScoreRules.h"
//singleton pt scor in functie de inamic
ScoreRules& ScoreRules::getInstance() {
    static ScoreRules instance;
    return instance;
}

int ScoreRules::getScoreForEnemyType(EnemyFactory::EnemyType type) const {
    switch (type) {
        case EnemyFactory::EnemyType::Basic:
            return 10; // 10p pt basic
        
            case EnemyFactory::EnemyType::Fast:
            return 15; // 15p pt fast

        case EnemyFactory::EnemyType::Tank:
            return 30; //30p pt tank

        default:
            return 10;
    }
}