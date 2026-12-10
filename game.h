#ifndef GAME_H
#define GAME_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef struct {
    char atkName[20];
    char defName[20];
    float multiplier;
} TypeEffect;
typedef struct {
    char name[20];
    TypeEffect effects[19];
} Type;
typedef enum {
    PHYSICAL,
    SPECIAL
} MoveCategory;
typedef struct {
    char name[30];
    Type type;
    MoveCategory category;
    int power;
    int range;
} Move;
typedef struct {
    int x;
    int y;
} Position;
typedef struct {
    char name[30];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;

    Move moves[4];
} Pokemon;
typedef struct {
    char name[30];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;
typedef struct {
    int roundNumber;
    char summary[200];
} RoundLog;
void initializeTypes(Type *types, Type *noneType);
void initializeMoves(Move **moves, int *moveCount, Type *types);
void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Type *types, Type *noneType,
                        Move *moves, int moveCount);
void initialize(Type *types, Type *noneType,
                Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2);
int calculateDistance(Position p1, Position p2);
void printBoard(Player *player1, Player *player2);
int isTeamDefeated(Player p);
float calculateDamage(Pokemon attacker, Move move, Pokemon defender);
int nextAliveIndex(Player *player);
int chooseMove(Player *p);
int choosePokemon(Player *p);
void showMoves(Pokemon p);
void showStatus(Player p1, Player p2);
void playRound(Player *p1, Player *p2,
               RoundLog *log, int roundNumber);
void game(Player *p1, Player *p2);
void freeMemory(Move *moves, Pokemon *pokemons);    
void addLogMessage(RoundLog *log, const char *message);   
void applyDamage(Player *p1, Player *p2,
                 int p1Action, int p1MoveIndex,
                 int p2Action, int p2MoveIndex,
                 RoundLog *log);

void doAttack(Player *attackerP, Player *defenderP,
              int moveIndex, RoundLog *log);                         

#endif