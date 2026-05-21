#include "GameState.h"
//state pattern
// constructorul porneste jocul direct in starea Playing
GameState::GameState()
    : currentState(State::Playing) {
}
//folosita la inceput si dupa restart
void GameState::setPlaying() {
    currentState = State::Playing;
}
//schimba starea in game over
//atunci cand player este atins de inamic
void GameState::setGameOver() {
    currentState = State::GameOver;
}
//verifica daca jocul este in starea Playing
bool GameState::isPlaying() const {
    return currentState == State::Playing;
}
//verifica daca jocul este in starea GameOver
bool GameState::isGameOver() const {
    return currentState == State::GameOver;
}