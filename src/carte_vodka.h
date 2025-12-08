#ifndef CARTE_VODKA
#define CARTE_VODKA

typedef struct Player {
    Vector2 position;
    Texture2D texture;
    float speed;
    bool canJump;
    bool canX_R;
    bool canX_L;
    Rectangle cameraPlayerACT;
    Rectangle cameraPlayer;
    Rectangle cameraPlayerUP;
    Rectangle cameraPlayerDOWN;
    Rectangle rectP;
} Player;

typedef struct EnvItem {
    Rectangle rect;
    int blocking;
    Color color;
} EnvItem;

int carte_vodka();

void UpdatePlayer(Player *player, EnvItem *envItems, int envItemsLength, float delta);

void UpdateCameraCenter(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);

#endif