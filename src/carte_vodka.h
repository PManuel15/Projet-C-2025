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

// pour mettre à jour l'executable
// gcc -c carte_vodka.c
// ar -rcs libcarte_vodka.a carte_vodka.o
// gcc menu.c -L. -lcarte_vodka -I. -o menu.out -lraylib -lm

// idee pour l'implementation : faire que le menu et les cartes ai la même taille de fenêtre + modifier
// le code de la carte pour que ça se lance sans crée une nouvelle page et il faut que l'etat pause soit
// implementé une seul fois pour toute les cartes pour permettre de revenir dans le menu