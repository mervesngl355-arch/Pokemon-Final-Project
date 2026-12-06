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
#endif