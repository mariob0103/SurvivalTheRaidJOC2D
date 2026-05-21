Survive The Raid

## DESCRIERE GENERALA
Survive The Raid este un joc 2D de tip top-down shooter realizat in C++ folosind biblioteca SFML.
Jucatorul controleaza un personaj aflat intr-o "arena", iar inamicii apar din marginile ecranului
incercand sa ajunga la el. Scopul jocului este sa supravetuiesti cat mai mult, astfel obtinand un 
scor cat mai mare.

Player-ul se misca folosind tastele W,A,S,D si poate trage cu ajutorul click stanga mouse.

## Functionalitati

- player controlabil de la tastatura
- tragere cu mouse-ul
- inamici care apar din toate directiile si urmaresc player-ul
- mai multe tipuri de inamici cu valoare de punctaj si rata de respawn diferita: Basic, Fast, Tank
- sistem de scor si best scor
- stare de Game Over
- restart R
- imagini sugestive pentru player si inamici
- coliziuni gloante-inamic sau player-inamic

## Structura

Proiectul este impartit in mai multe clase:
- Game - controleaza logica principala a jocului
- Entity - clasa abstracta de baza pentru entitatile din joc
- Player - reprezinta personajul controlat de jucator
- Enemy - reprezinta inamicii
- Bullet - clasa ce reprezinta gloantele trase de player
- EnemyFactory - creeaza inamici de diferite tipuri
- EnemyStatsDatabase - pastreaza proprietatile inamicilor
- ScoreRules - gestioneaza regulile de punctaj in functie de inamic
- GameState - gestioneaza starea jocului
- StatisticTracker - clasa template pentru score si best score
- ValueLimiter - clasa template pentru limitarea vietii inamicului la 0 sau maxHealth in caz de regenerare

Pentru compilare am folosit comanda:
- g++ main.cpp Game.cpp Player.cpp Enemy.cpp Bullet.cpp EnemyFactory.cpp ScoreRules.cpp EnemyStatsDatabase.cpp GameState.cpp -o game.exe -std=c++17 -lsfml-graphics -lsfml-window -lsfml-system
