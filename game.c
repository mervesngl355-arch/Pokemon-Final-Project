
#include "game.h"

void initializeTypes(Type *types, Type *noneType) {
    FILE *f = fopen("types.txt", "r");

    if (f == NULL) {
        printf("Error: Could not open types.txt\n");
        exit(1);
    }

    for (int i = 0; i < 18; i++) {
        fscanf(f, "%19s", types[i].name);

        for (int j = 0; j < 18; j++) {
            char defName[20];
            float multiplier;

            fscanf(f, "%19s %f", defName, &multiplier);

            strcpy(types[i].effects[j].atkName, types[i].name);
            strcpy(types[i].effects[j].defName, defName);
            types[i].effects[j].multiplier = multiplier;
        }

        strcpy(types[i].effects[18].atkName, types[i].name);
        strcpy(types[i].effects[18].defName, "None");
        types[i].effects[18].multiplier = 1.0;
    }

    fclose(f);

    strcpy(noneType->name, "None");

    for (int j = 0; j < 18; j++) {
        strcpy(noneType->effects[j].atkName, "None");
        strcpy(noneType->effects[j].defName, types[j].name);
        noneType->effects[j].multiplier = 1.0;
    }

    strcpy(noneType->effects[18].atkName, "None");
    strcpy(noneType->effects[18].defName, "None");
    noneType->effects[18].multiplier = 1.0;
}


void initializeMoves(Move **moves, int *moveCount, Type *types) {
    FILE *f = fopen("moves.txt", "r");

    if (f == NULL) {
        printf("Error: Could not open moves.txt\n");
        exit(1);
    }

    char line[200];
    *moveCount = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        (*moveCount)++;
    }

    *moves = malloc(*moveCount * sizeof(Move));

    if (*moves == NULL) {
        printf("Error: Memory allocation failed\n");
        fclose(f);
        exit(1);
    }

    rewind(f);

    for (int i = 0; i < *moveCount; i++) {
        char moveName[30];
        char typeName[30];
        char categoryS[30];
        float power;

        if (fscanf(f, "%29s %29s %29s %f",
                   moveName, typeName, categoryS, &power) != 4) {
            printf("Error: Invalid move data\n");
            fclose(f);
            free(*moves);
            exit(1);
        }

        strcpy((*moves)[i].name, moveName);

        int typeIndex = -1;

        for (int k = 0; k < 18; k++) {
            if (strcmp(types[k].name, typeName) == 0) {
                typeIndex = k;
                break;
            }
        }

        if (typeIndex == -1) {
            printf("Error: Unknown move type\n");
            fclose(f);
            free(*moves);
            exit(1);
        }

        (*moves)[i].type = types[typeIndex];

        if (strcmp(categoryS, "Physical") == 0) {
            (*moves)[i].category = PHYSICAL;
            (*moves)[i].range = 2;
        }
        else if (strcmp(categoryS, "Special") == 0) {
            (*moves)[i].category = SPECIAL;
            (*moves)[i].range = 4;
        }
        else {
            printf("Error: Invalid move category\n");
            fclose(f);
            free(*moves);
            exit(1);
        }

        (*moves)[i].power = (int)power;
    }

    fclose(f);

}

void initializePokemons(Pokemon **pokemons, int *pokemonCount,
                        Type *types, Type *noneType,
                        Move *moves, int moveCount) {

    FILE *f = fopen("pokemon.txt", "r");

    if (f == NULL) {
        printf("Error opening pokemon.txt\n");
        exit(1);
    }

    char line[200];
    *pokemonCount = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        (*pokemonCount)++;
    }

    *pokemons = malloc(*pokemonCount * sizeof(Pokemon));

    if (*pokemons == NULL) {
        printf("Memory allocation failed!\n");
        fclose(f);
        exit(1);
    }

    rewind(f);

    for (int i = 0; i < *pokemonCount; i++) {

        char pokemonName[30];
        char type1Name[30];
        char type2Name[30];

        int maxHP, attack, defense, spAtk, spDef, speed;

        if (fscanf(f, "%29s %29s %29s %d %d %d %d %d %d",
                   pokemonName, type1Name, type2Name,
                   &maxHP, &attack, &defense,
                   &spAtk, &spDef, &speed) != 9) {

            printf("Error reading Pokemon data!\n");
            free(*pokemons);
            fclose(f);
            exit(1);
        }

        strcpy((*pokemons)[i].name, pokemonName);

        int type1Index = -1;

        for (int k = 0; k < 18; k++) {
            if (strcmp(types[k].name, type1Name) == 0) {
                type1Index = k;
                break;
            }
        }

        if (type1Index == -1) {
            printf("Type not found: %s\n", type1Name);
            free(*pokemons);
            fclose(f);
            exit(1);
        }

        (*pokemons)[i].types[0] = types[type1Index];

        if (strcmp(type2Name, "-") == 0) {
            (*pokemons)[i].types[1] = *noneType;
        } else {

            int type2Index = -1;

            for (int k = 0; k < 18; k++) {
                if (strcmp(types[k].name, type2Name) == 0) {
                    type2Index = k;
                    break;
                }
            }

            if (type2Index == -1) {
                printf("Type not found: %s\n", type2Name);
                free(*pokemons);
                fclose(f);
                exit(1);
            }

            (*pokemons)[i].types[1] = types[type2Index];
        }

        (*pokemons)[i].maxHP = maxHP;
        (*pokemons)[i].currentHP = maxHP;
        (*pokemons)[i].attack = attack;
        (*pokemons)[i].defense = defense;
        (*pokemons)[i].spAtk = spAtk;
        (*pokemons)[i].spDef = spDef;
        (*pokemons)[i].speed = speed;

        int chosen[4];
        int chosenSize = 0;

        while (chosenSize < 4) {

            int moveIndex = rand() % moveCount;
            int isDuplicate = 0;

            for (int j = 0; j < chosenSize; j++) {
                if (chosen[j] == moveIndex) {
                    isDuplicate = 1;
                    break;
                }
            }

            if (isDuplicate == 0) {
                chosen[chosenSize] = moveIndex;

                (*pokemons)[i].moves[chosenSize] = moves[moveIndex];

                chosenSize++;
            }
        }
    }

    fclose(f);
}

void initialize(Type *types, Type *noneType,
                Move **moves, int *moveCount,
                Pokemon **pokemons, int *pokemonCount,
                Player *player1, Player *player2) {

    srand(time(NULL));

    initializeTypes(types, noneType);

    initializeMoves(moves, moveCount, types);

    initializePokemons(pokemons, pokemonCount,
                       types, noneType, *moves, *moveCount);

    strcpy(player1->name, "Tarik");
    strcpy(player2->name, "Yusuf");

    int chosen[12];
    int chosenSize = 0;

    for (int i = 0; i < 12; i++) {

        int pokemonIndex;
        int isDuplicate;

        do {
            pokemonIndex = rand() % (*pokemonCount);
            isDuplicate = 0;

            for (int j = 0; j < chosenSize; j++) {
                if (chosen[j] == pokemonIndex) {
                    isDuplicate = 1;
                    break;
                }
            }

        } while (isDuplicate == 1);

        chosen[chosenSize] = pokemonIndex;
        chosenSize++;

        if (i < 6) {
            player1->Pokemons[i] = (*pokemons)[pokemonIndex];
        } else {
            player2->Pokemons[i - 6] = (*pokemons)[pokemonIndex];
        }
    }

    player1->currentIndex = 1;
    player2->currentIndex = 1;

    player1->position.x = 0;
    player1->position.y = 4;

    player2->position.x = 9;
    player2->position.y = 4;
}
int calculateDistance(Position p1, Position p2) {
    int distance = abs(p1.x - p2.x) + abs(p1.y - p2.y);
    return distance;
}




