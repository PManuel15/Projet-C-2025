#ifndef CARTE_POLYTECH
#define CARTE_POLYTECH

#include "piege.h"

int carte_Polytech(int nbJoueur);

void UpdateCameraCenterPolytech(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
void UpdatePlayerPolytech(Player *player, EnvItem *envItems, int envItemsLength, float delta);

#endif