#pragma once
// clasa template care urmareste statisticile SCOR
// scor curent si cel mai bun scor
template <typename T>
class StatisticTracker {
    T currentValue;
    T highestValue;

public:
    StatisticTracker()
        : currentValue(0), highestValue(0) {
    }

    explicit StatisticTracker(T initialValue)
        : currentValue(initialValue), highestValue(initialValue) {
    }

    void add(T amount) {
        currentValue += amount; // adauga valoare la scorul curent

        if (currentValue > highestValue) {
            highestValue = currentValue; // daca scorul curent bate highest score il inlocuieste
        }
    }

    void reset() {
        currentValue = 0;
    } // reseteaza scorul curent 

    T getCurrentValue() const {
        return currentValue;
    }

    T getHighestValue() const {
        return highestValue;
    }
};