#ifndef CARTE_SQUID
#define CARTE_SQUID

#include "piege.h"
#include <unistd.h>

int carte_squidGame(int nbJoueur);
void UpdatePlayerSquid(Player *player, EnvItem *envItems, int envItemsLength, float delta);
void UpdateCameraCenterSquid(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);

#endif