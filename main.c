#include "game.h"

int main() {

    Type types[18];
    Type noneType;

    Move *moves = NULL;
    int moveCount = 0;

    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    Player player1;
    Player player2;

    initialize(types, &noneType,
               &moves, &moveCount,
               &pokemons, &pokemonCount,
               &player1, &player2);

    game(&player1, &player2);

    freeMemory(moves, pokemons);

    return 0;
}