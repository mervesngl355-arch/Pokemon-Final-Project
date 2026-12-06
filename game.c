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
