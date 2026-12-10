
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
    if (*pokemonCount == 0 || moveCount < 4) {
    printf("Not enough Pokemon or Moves data!\n");
    fclose(f);
    exit(1);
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
     if (*pokemonCount < 12) {
         printf("At least 12 Pokemon are required!\n");
         exit(1);
    }

    strcpy(player1->name, "Merve");
    strcpy(player2->name, "Safiye");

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
void printBoard(Player *player1, Player *player2) {

    printf("    0 1 2 3 4 5 6 7 8 9\n");

    for (int y = 0; y < 10; y++) {

        printf("%2d  ", y);

        for (int x = 0; x < 10; x++) {

            if (x == player1->position.x &&
                y == player1->position.y) {

                printf("1 ");

            } else if (x == player2->position.x &&
                       y == player2->position.y) {

                printf("2 ");

            } else {

                printf(". ");
            }
        }

        printf("\n");
    }

    Pokemon *pokemon1 = &player1->Pokemons[player1->currentIndex - 1];
    Pokemon *pokemon2 = &player2->Pokemons[player2->currentIndex - 1];

    printf("\n1: %s HP %d/%d (%d,%d)\n",
           pokemon1->name, pokemon1->currentHP, pokemon1->maxHP,
           player1->position.x, player1->position.y);

    printf("2: %s HP %d/%d (%d,%d)\n",
           pokemon2->name, pokemon2->currentHP, pokemon2->maxHP,
           player2->position.x, player2->position.y);

    printf("Distance: %d\n",
           calculateDistance(player1->position, player2->position));
}

void applyDamage(Player *p1, Player *p2,
                 int p1Action, int p1MoveIndex,
                 int p2Action, int p2MoveIndex,
                 RoundLog *log) {

    int p1CanAttack = (p1Action == 1);
    int p2CanAttack = (p2Action == 1);

    Pokemon *a = &p1->Pokemons[p1->currentIndex - 1];
    Pokemon *b = &p2->Pokemons[p2->currentIndex - 1];

    int p1First = (a->speed >= b->speed);

    if (p1First) {

        if (p1CanAttack && !isTeamDefeated(*p2)) {
            doAttack(p1, p2, p1MoveIndex, log);
        }

        if (p2CanAttack && b->currentHP > 0 &&
            !isTeamDefeated(*p1)) {
            doAttack(p2, p1, p2MoveIndex, log);
        }

    } else {

        if (p2CanAttack && !isTeamDefeated(*p1)) {
            doAttack(p2, p1, p2MoveIndex, log);
        }

        if (p1CanAttack && a->currentHP > 0 &&
            !isTeamDefeated(*p2)) {
            doAttack(p1, p2, p1MoveIndex, log);
        }
    }
}

float calculateDamage(Pokemon attacker, Move move, Pokemon defender) {

    float atkValue, defValue;

    if (move.category == PHYSICAL) {
        atkValue = (float)attacker.attack;
        defValue = (float)defender.defense;
    } else {
        atkValue = (float)attacker.spAtk;
        defValue = (float)defender.spDef;
    }

    if (defValue <= 0) {
        return 0.0f;
    }

    float type1 = 1.0f;
    float type2 = 1.0f;

    for (int i = 0; i < 19; i++) {

        if (strcmp(move.type.effects[i].defName,
                   defender.types[0].name) == 0) {
            type1 = move.type.effects[i].multiplier;
        }

        if (strcmp(move.type.effects[i].defName,
                   defender.types[1].name) == 0) {
            type2 = move.type.effects[i].multiplier;
        }
    }

    float stab = 1.0f;

    if (strcmp(move.type.name, attacker.types[0].name) == 0 ||
        strcmp(move.type.name, attacker.types[1].name) == 0) {
        stab = 1.5f;
    }

    float damage = (float)move.power *
                   (atkValue / defValue) *
                   type1 * type2 * stab;

    return damage;
}
void addLogMessage(RoundLog *log, const char *message) {
    int currentLength = strlen(log->summary);

    snprintf(log->summary + currentLength,
             sizeof(log->summary) - currentLength,
             "%s%s",
             currentLength > 0 ? " | " : "",
             message);
}


void playRound(Player *p1, Player *p2,
               RoundLog *log, int roundNumber) {

    log->roundNumber = roundNumber;
    log->summary[0] = '\0';

    int p1Action, p2Action;
    int p1MoveIndex = 0, p2MoveIndex = 0;

    int p1X = p1->position.x;
    int p1Y = p1->position.y;
    int p2X = p2->position.x;
    int p2Y = p2->position.y;

    int p1Moving = 0, p2Moving = 0;
    int p1Moved = 0, p2Moved = 0;

    printBoard(p1, p2);
    showStatus(*p1, *p2);

    do {
        printf("\n%s choose:\n", p1->name);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("3 - Move\n");
        printf("Your choice: ");
        scanf("%d", &p1Action);
    } while (p1Action < 1 || p1Action > 3);

    do {
        printf("\n%s choose:\n", p2->name);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("3 - Move\n");
        printf("Your choice: ");
        scanf("%d", &p2Action);
    } while (p2Action < 1 || p2Action > 3);

    if (p1Action == 1) {
        p1MoveIndex = chooseMove(p1);
    }
    else if (p1Action == 2) {

        p1->currentIndex = choosePokemon(p1);

        printf("%s changed Pokemon -> %s\n",
               p1->name,
               p1->Pokemons[p1->currentIndex - 1].name);

        char message[100];

        snprintf(message, sizeof(message),
                 "%s changed Pokemon to %s",
                 p1->name,
                 p1->Pokemons[p1->currentIndex - 1].name);

        addLogMessage(log, message);
    }

    if (p2Action == 1) {
        p2MoveIndex = chooseMove(p2);
    }
    else if (p2Action == 2) {

        p2->currentIndex = choosePokemon(p2);

        printf("%s changed Pokemon -> %s\n",
               p2->name,
               p2->Pokemons[p2->currentIndex - 1].name);

        char message[100];

        snprintf(message, sizeof(message),
                 "%s changed Pokemon to %s",
                 p2->name,
                 p2->Pokemons[p2->currentIndex - 1].name);

        addLogMessage(log, message);
    }

    if (p1Action == 3) {

        do {
            printf("%s enter new position (x y): ", p1->name);
            scanf("%d %d", &p1X, &p1Y);

            Position target = {p1X, p1Y};

            int distance = calculateDistance(p1->position, target);

            if (p1X < 0 || p1X > 9 || p1Y < 0 || p1Y > 9 ||
                distance < 1 || distance > 3 ||
                (p1X == p2->position.x && p1Y == p2->position.y)) {

                printf("Invalid position! Try again.\n");
            }
            else {
                p1Moving = 1;
                break;
            }

        } while (1);
    }

    if (p2Action == 3) {

        do {
            printf("%s enter new position (x y): ", p2->name);
            scanf("%d %d", &p2X, &p2Y);

            Position target = {p2X, p2Y};

            int distance = calculateDistance(p2->position, target);

            if (p2X < 0 || p2X > 9 || p2Y < 0 || p2Y > 9 ||
                distance < 1 || distance > 3 ||
                (p2X == p1->position.x && p2Y == p1->position.y)) {

                printf("Invalid position! Try again.\n");
            }
            else {
                p2Moving = 1;
                break;
            }

        } while (1);
    }

    Pokemon *a = &p1->Pokemons[p1->currentIndex - 1];
    Pokemon *b = &p2->Pokemons[p2->currentIndex - 1];

    int p1First = (a->speed >= b->speed);

    if (p1First) {

        if (p1Moving) {
            p1->position.x = p1X;
            p1->position.y = p1Y;
            p1Moved = 1;
        }

        if (p2Moving) {

            if (p2X == p1->position.x &&
                p2Y == p1->position.y) {

                printf("%s movement cancelled! Position is occupied.\n",
                       p2->name);
            }
            else {
                p2->position.x = p2X;
                p2->position.y = p2Y;
                p2Moved = 1;
            }
        }

    }
    else {

        if (p2Moving) {
            p2->position.x = p2X;
            p2->position.y = p2Y;
            p2Moved = 1;
        }

        if (p1Moving) {

            if (p1X == p2->position.x &&
                p1Y == p2->position.y) {

                printf("%s movement cancelled! Position is occupied.\n",
                       p1->name);
            }
            else {
                p1->position.x = p1X;
                p1->position.y = p1Y;
                p1Moved = 1;
            }
        }
    }

    if (p1Moved) {

        char message[100];

        snprintf(message, sizeof(message),
                 "%s moved to (%d, %d)",
                 p1->name,
                 p1->position.x,
                 p1->position.y);

        addLogMessage(log, message);
    }

    if (p2Moved) {

        char message[100];

        snprintf(message, sizeof(message),
                 "%s moved to (%d, %d)",
                 p2->name,
                 p2->position.x,
                 p2->position.y);

        addLogMessage(log, message);
    }

    printf("\nSpeed -> %s: %d | %s: %d\n",
           a->name, a->speed,
           b->name, b->speed);

    applyDamage(p1, p2, p1Action, p1MoveIndex,
            p2Action, p2MoveIndex, log);

    if (!isTeamDefeated(*p1) &&
        p1->Pokemons[p1->currentIndex - 1].currentHP <= 0) {

        int nextIndex = nextAliveIndex(p1);

        if (nextIndex != -1) {
            p1->currentIndex = nextIndex;
        }
    }

    if (!isTeamDefeated(*p2) &&
        p2->Pokemons[p2->currentIndex - 1].currentHP <= 0) {

        int nextIndex = nextAliveIndex(p2);

        if (nextIndex != -1) {
            p2->currentIndex = nextIndex;
        }
    }

    if (!isTeamDefeated(*p1) && !isTeamDefeated(*p2)) {
        printBoard(p1, p2);
    }
}

int chooseMove(Player *p) {

    int choice;

    printf("\n%s, choose your move:\n", p->name);

    showMoves(p->Pokemons[p->currentIndex - 1]);

    while (1) {

        printf("Select move (1-4): ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 4) {
            return choice - 1;
        }
        else {
            printf("Invalid choice.\n");
        }
    }
}
int choosePokemon(Player *p) {

    int choice;

    while (1) {

        printf("Available Pokemon (only alive ones can be selected):\n");

        for (int i = 0; i < 6; i++) {

            if (p->Pokemons[i].currentHP > 0) {

                printf("%d - %s (HP: %d/%d)\n",
                       i + 1,
                       p->Pokemons[i].name,
                       p->Pokemons[i].currentHP,
                       p->Pokemons[i].maxHP);

            } else {

                printf("%d - %s (FAINTED)\n",
                       i + 1,
                       p->Pokemons[i].name);
            }
        }

        printf("Select Pokemon (1-6): ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 6 &&
            p->Pokemons[choice - 1].currentHP > 0) {

            return choice;
        } else {

            printf("Invalid choice. Select an alive Pokemon.\n");
        }
    }
}
void showMoves(Pokemon p) {

    printf("\nMoves:\n");

    for (int i = 0; i < 4; i++) {

        printf("%d - %s (Range: %d)\n",
               i + 1,
               p.moves[i].name,
               p.moves[i].range);
    }
}
void showStatus(Player p1, Player p2) {

    printf("\n----------------------------------\n");

    printf("%s: %s (HP: %d/%d)\n",
           p1.name,
           p1.Pokemons[p1.currentIndex - 1].name,
           p1.Pokemons[p1.currentIndex - 1].currentHP,
           p1.Pokemons[p1.currentIndex - 1].maxHP);

    printf("%s: %s (HP: %d/%d)\n",
           p2.name,
           p2.Pokemons[p2.currentIndex - 1].name,
           p2.Pokemons[p2.currentIndex - 1].currentHP,
           p2.Pokemons[p2.currentIndex - 1].maxHP);

    printf("----------------------------------\n");
}
int isTeamDefeated(Player p) {
    for (int i = 0; i < 6; i++) {
        if (p.Pokemons[i].currentHP > 0)
            return 0;
    }
    return 1;
}
int nextAliveIndex(Player *p) {
    for (int i = 0; i < 6; i++) {
        if (p->Pokemons[i].currentHP > 0) {
            return i + 1;
        }
    }
    return -1;
}

void doAttack(Player *attackerP, Player *defenderP,
              int moveIndex, RoundLog *log) {

    Pokemon *attacker =
        &attackerP->Pokemons[attackerP->currentIndex - 1];

    Pokemon *defender =
        &defenderP->Pokemons[defenderP->currentIndex - 1];

    Move selectedMove = attacker->moves[moveIndex];

    int distance = calculateDistance(
        attackerP->position,
        defenderP->position
    );

    char message[150];

    if (distance > selectedMove.range) {

        printf("Attack missed! Out of range.\n");

        snprintf(message, sizeof(message),
                 "%s missed with %s (out of range)",
                 attacker->name,
                 selectedMove.name);

        addLogMessage(log, message);

        return;
    }

    float dmgF = calculateDamage(
        *attacker,
        selectedMove,
        *defender
    );

    int damage = (int)(dmgF + 0.5f);

    defender->currentHP -= damage;

    if (defender->currentHP < 0) {
        defender->currentHP = 0;
    }

    printf("%s used %s! %d damage\n",
           attacker->name,
           selectedMove.name,
           damage);

    snprintf(message, sizeof(message),
             "%s used %s (%d damage)",
             attacker->name,
             selectedMove.name,
             damage);

    addLogMessage(log, message);

    if (defender->currentHP == 0) {

        printf("%s fainted!\n", defender->name);

        snprintf(message, sizeof(message),
                 "%s fainted",
                 defender->name);

        addLogMessage(log, message);

        defenderP->currentIndex = nextAliveIndex(defenderP);

        if (defenderP->currentIndex != -1) {

            Pokemon *nextPokemon =
                &defenderP->Pokemons[defenderP->currentIndex - 1];

            printf("%s switched to: %s\n",
                   defenderP->name,
                   nextPokemon->name);

            snprintf(message, sizeof(message),
                     "%s switched to %s",
                     defenderP->name,
                     nextPokemon->name);

            addLogMessage(log, message);
        }
    }
}

void game(Player *p1, Player *p2) {

    RoundLog *logs = NULL;
    int logCount = 0;

    printf("Pokemon Battle Starts! %s vs %s\n",
           p1->name, p2->name);

    while (!isTeamDefeated(*p1) && !isTeamDefeated(*p2)) {

        RoundLog *temp = realloc(
            logs, (logCount + 1) * sizeof(RoundLog)
        );

        if (temp == NULL) {
            printf("Memory reallocation failed!\n");
            free(logs);
            exit(1);
        }

        logs = temp;

        playRound(p1, p2, &logs[logCount], logCount + 1);

        logCount++;
    }

    if (isTeamDefeated(*p1))
        printf("\nWinner: %s\n", p2->name);
    else
        printf("\nWinner: %s\n", p1->name);

    printf("\n========== BATTLE HISTORY ==========\n");

    for (int i = 0; i < logCount; i++) {
        printf("Round %d: %s\n",
               logs[i].roundNumber,
               logs[i].summary);
    }

    free(logs);
}

void freeMemory(Move *moves, Pokemon *pokemons) {

    free(moves);
    free(pokemons);

    printf("\nMemory successfully freed!\n");
}
