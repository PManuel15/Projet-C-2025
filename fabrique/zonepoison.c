#include <raylib.h>
#include <stdio.h>
#include <math.h>



// note à moi même : ajouter une option pour permettre au joueur d'esquiver la zone de poison en sautant et rajouter le son d'explosion à trouver sur ytb en mp3
// définitions du Jeu 
#define POISON_TIME_LIMIT 0.5f // temps en secondes avant l'explosion
#define SCREEN_WIDTH 800  // largeur du cadre en pixel 
#define SCREEN_HEIGHT 450 // longeur du cadre en pixel 

// structures de Données 

// structure pour le joueur à modifier avec notre canard pour le premier théme etc  
typedef struct Player {
    Rectangle rect;          // position et dimensions du joueur à modifier 
    Color color;             // couleur du joueur
    bool isAlive;            // le joueur est-il en vie?
    float fallSpeed;         // Vitesse de chute pour l'animation de mort
} Player;

// structure pour la zone de poison
typedef struct PoisonZone {
    Rectangle rect;          // position et dimensions de la zone
    bool isActive;           // la zone active ?
    bool isPoisoned;         // le joueur à l'intérieur ?
    float timer;             // compteur de temps
    bool hasExploded;        // explosion a eu lieu ?
    float explosionRadius;   // rayon pour l'effet visuel de l'explosion
    float maxExplosionRadius;// rayon maximal de l'explosion
} PoisonZone;

// variables Globales pouvant être utilisées partout dans le code 
Sound explosionSound; // le son de l'explosion
Player player;  // le joueur qui va mourir à modifier selon les maps 
PoisonZone poisonZone; // la zone de poison où le joueur meurt 

// déclaration de fonction ->  nécessaire pour orga,niser et structurer notre code 
void InitGame(void); // initialise tous les éléments du jeu (joueur, zone poison, sons…)
void UpdateGame(void); // pour mettre à jour la logique du jeu à chaque iamge  (déplacements, collisions...)
void DrawGame(void); //  pour dessiner les éléments du jeu a l'écran 
void UnloadGame(void); // pour libérer le jeu à la fin 




int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Zone de Poison pour les joueurs"); // ajouter ca quand j'aurais le son : InitAudioDevice() qui initialise mon audio et mettre apres unloadgame() -> CloseAudioDevice();     // fermeture de l'audio
    SetTargetFPS(60);       // fixe le jeu pour qu'il définisse 60 images par secondes et que ce soit fluide 

    InitGame(); 

    // boucle principale du jeu
    while (!WindowShouldClose()) {
        UpdateGame();
        DrawGame();
    }

    
    CloseWindow();          // fermeture de la fenêtre
    return 0;
}


void InitGame(void) {
    // initialisation du Joueur (rectangle simple) prendre le personnage de phillipo 
    player = (Player){
        (Rectangle){ 50, SCREEN_HEIGHT / 2 - 15, 30, 30 },
        GREEN,
        true,
        0.0f
    };

    // initialisation de la Zone de Poison (rectangle de 100x50 au centre)
    poisonZone = (PoisonZone){
        (Rectangle){ SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 25, 200, 50 },
        true,
        false,
        0.0f,
        false,
        0.0f,
        150.0f
    };

    // charger le son d'explosion dans un fichier quand j'en aurais un :  explosionSound = LoadSound("nom_fichier_explosion");
}


// Logique du Jeu)

void UpdateGame(void) {
    float deltaTime = GetFrameTime();

    // faire déplacer le joueur
    if (player.isAlive) {
        if (IsKeyDown(KEY_RIGHT)) player.rect.x += 3;
        if (IsKeyDown(KEY_LEFT)) player.rect.x -= 3;
       

        // si il y'a une collision entre le joueur et la zone de poison 
        if (CheckCollisionRecs(player.rect, poisonZone.rect)) {
            if (!poisonZone.isPoisoned) {
                // empoisonnement
                poisonZone.isPoisoned = true;
                poisonZone.timer = 0.0f; // réinitialiser le timer
                printf("Joueur dans la zone de poison. Début du compte à rebours...\n");
            }
        } else {
            // pas de collision le joueur sort de la zone 
            poisonZone.isPoisoned = false;
            poisonZone.timer = 0.0f;
            printf("Joueur toujours vivant!\n");
        }

        // logique du Timer pour l'explosion
        if (poisonZone.isPoisoned) {
            poisonZone.timer += deltaTime;

            if (poisonZone.timer >= POISON_TIME_LIMIT) {
                // le temps est écoulé -> explosion 
                player.isAlive = false;       
                poisonZone.hasExploded = true; // effet visuel de l'explosion 
                //PlaySound(explosionSound);   si je met le son de l'explosion ensuite 
                player.fallSpeed = 5.0f;    
                printf("BOOM ! Le joueur est mort.\n");
                
                
              
            }
        }
    }

    // mort du joueur 
    if (!player.isAlive) {
        
        player.rect.y += player.fallSpeed;
        player.fallSpeed += 0.2f; 
        player.color = DARKGRAY;  // couleur changée -> indiquer la mort

        // animation pour l'explosion 
        if (poisonZone.hasExploded) {
            if (poisonZone.explosionRadius < poisonZone.maxExplosionRadius) {
                poisonZone.explosionRadius += 5.0f; 
            }
        }
    }
    
    // recommener le jeu au début 
    if (!player.isAlive && IsKeyPressed(KEY_SPACE)) {
        InitGame(); 
    }
}


// Graphisme 

void DrawGame(void) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    
    // dessin de la zone de poison
    if (poisonZone.isActive) {
        // la couleur devient plus intense/rouge quand le compte à rebours est en cours
        Color poisonColor = Fade(LIME, 0.5f);
        if (poisonZone.isPoisoned) {
            // clignotement léger ou changement de couleur
            float flash = (sinf(GetTime() * 10.0f) * 0.1f) + 0.4f;
            poisonColor = Fade(RED, flash);
        }
        DrawRectangleRec(poisonZone.rect, poisonColor);
        DrawRectangleLinesEx(poisonZone.rect, 2, DARKGREEN);
        
        // afficher le compte à rebours si empoisonné
        if (poisonZone.isPoisoned && !poisonZone.hasExploded) {
            float remaining = POISON_TIME_LIMIT - poisonZone.timer;
            DrawText(TextFormat("Danger: %.1f s", remaining), 
                     poisonZone.rect.x, poisonZone.rect.y - 20, 20, MAROON);
        }
    }

    // dessin de l'effet d'explosion
    if (poisonZone.hasExploded) {
        Color explosionColor = Fade(ORANGE, 1.0f - (poisonZone.explosionRadius / poisonZone.maxExplosionRadius));
        // dessine un cercle en expansion centré sur la zone de poison
        DrawCircle(poisonZone.rect.x + poisonZone.rect.width / 2, 
                   poisonZone.rect.y + poisonZone.rect.height / 2, 
                   poisonZone.explosionRadius, explosionColor);
    }

    // dessin du joueur ( à modifier )
    DrawRectangleRec(player.rect, player.color);

    // UI
    /*if (!player.isAlive) {
        DrawText("MORT! (Pressez ESPACE pour recommencer)", 
                 SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 + 50, 30, BLACK);
    }
    */


    EndDrawing();
}


// déchargement des ressources

/*void UnloadGame(void) {
    UnloadSound(explosionSound);
} */