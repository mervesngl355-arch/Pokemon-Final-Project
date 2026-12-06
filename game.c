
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

