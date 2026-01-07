#ifndef CARTE_HORREUR
#define CARTE_HORREUR

#include "piege.h"

typedef struct {
    Vector2 position;
    Texture2D texture;
    float speed;
    bool canJump;
    bool canX_L;
    bool canX_R;
    Rectangle cameraPlayerACT;
    Rectangle cameraPlayer;
    Rectangle cameraPlayerUP;
    Rectangle cameraPlayerDOWN;
    Rectangle rectP;
    int currentFloor;
} PlayerHorror;

int carte_horreur();

//void NextToStairs(PlayerHorror *player);

void UpdatePlayerHorror(PlayerHorror *player, EnvItem *envItems, int envItemsLength, float delta);

void UpdateCameraCenterHorror(Camera2D *camera, PlayerHorror *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);

#endif