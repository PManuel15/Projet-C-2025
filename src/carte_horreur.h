#ifndef CARTE_HORREUR
#define CARTE_HORREUR

#include "piege.h"


int carte_horreur(int nbJoueur);

void UpdatePlayerHorror(Player *player, EnvItem *envItems, int envItemsLength, float delta);

void UpdateCameraCenterHorror(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);

#endif