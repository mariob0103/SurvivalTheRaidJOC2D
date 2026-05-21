#pragma once

class GameState {
public:
    enum class State {
        Playing,
        GameOver
    };
    State currentState;
    GameState();

    void setPlaying();
    void setGameOver();

    bool isPlaying() const;
    bool isGameOver() const;
};