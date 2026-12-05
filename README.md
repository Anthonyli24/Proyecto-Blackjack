# Blackjack (C++)

A console Blackjack game for up to 7 players against an automated dealer, built in C++ for the **Programming I** course at the National University of Costa Rica (UNA), 2022.

## Features

- Standard 52-card deck (4 suits), shuffled for every new game.
- 1 to 7 players, each with a unique nickname, against the dealer ("CASA").
- Players hit or stand; the turn ends automatically on 21 or on a bust.
- The dealer reveals the hidden card and draws until reaching at least 17.
- Results for every player at the end of the round: win, lose or push.
- Save a game in progress and load it later.

## Design

- **Object-oriented model:** `JugadorGenerico` is an abstract base class with pure virtual methods; `Jugador` (player) and `Crupier` (dealer) inherit from it and are used polymorphically.
- **Custom data structures:**
  - Each hand (`ListaMano`) and the list of participants (`ListaJugadores`) are singly linked lists built from scratch with their own node classes (`NodoM`, `NodoJ`).
  - The deck (`Mazo`) is a dynamically allocated array of card pointers, generated with two nested loops (suits × ranks).
- **Card encoding:** cards are stored as numbers (rank and suit) and turned into symbols only when printed. An Ace counts as 11 when that does not bust the hand, otherwise as 1.
- **Persistence:** players and hands are saved to text files in the `partidas/` folder and loaded with file streams.

## Project structure

```
include/   class headers (.h)
src/       implementations (.cpp) and main.cpp
```

## How to build

Requires a C++14 compiler. On Windows, install g++ through [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-ucrt-x86_64-gcc`) and add `C:\msys64\ucrt64\bin` to your PATH.

From the root of the repository:

```
g++ -std=c++14 -Iinclude src/*.cpp -o blackjack.exe
./blackjack.exe
```

Run the game from the repository root so saved games go to `partidas/`.

## Authors

- Sebastián Álvarez Gómez
- Anthony Li Perera