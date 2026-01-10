#include "raylib.h"
#include "raymath.h"
#include "carte_squidgame.h"
#include "carte_vodka.h"
#include <stddef.h>



// ajouter un obsatcle ou on doit y passer par en dessous 
#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f

#define HELICO 0
#define PlateformeTomb 1
#define Poursuivant 2
#define Pique 3
#define BallDemolition 4


int carte_squidGame(int nbJoueur){

    bool mort = false;
    bool pause = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;

    // Textures du perso 
    Texture2D Perso = LoadTexture("image/SquidGameImages/squigameperso.png");
    Texture2D PersoDOWN = LoadTexture("image/SquidGameImages/squigameperso.png"); // quand il regarde en bas
    Texture2D PersoUP = LoadTexture("image/SquidGameImages/saute2.png"); 
    Texture2D PersoDeath = LoadTexture("image/SquidGameImages/persosquidmort.png"); // mort 
    Texture2D PersoTaunt = LoadTexture("image/SquidGameImages/squigameperso.png"); // la provocation quand mon perso gagne 


    Texture2D backG = LoadTexture("image/SquidGameImages/fondMapsquid.png");

    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { GetScreenWidth()/2.0f, GetScreenHeight()/1.58f, Perso.width, Perso.height };

    // initialisation du personnage
    Player player = { 0 };
    player.position = (Vector2){-300, 500};
    player.texture = Perso;
    player.speed = 0;
    player.canJump = false;
    player.canX_L = false;
    player.canX_R = false;
    player.cameraPlayerACT = destRecPlayer;
    player.cameraPlayerUP = destRecPlayer;


    //positionnement des colisions pour le back ground 
    EnvItem envItems[] = {
        {{ -1500, 504, 13000, 200 }, 1, BLANK}, // les deux premieres (x,y)-> les points à partir desquels je dessine 
        {{ 928, 398, 192, 140 }, 1, GRAY }, // les deux derniers -> longueur vers la droite et largeur vers le bas 
        {{ 2000, 424, 150, 20 }, 1, PINK},
        {{ 2200, 344, 150, 20 }, 1, BLUE},
        {{ 2400, 264, 150, 20 }, 1, PURPLE},
        {{ 2600, 184, 150, 20 }, 1, GRAY},
        {{ 2000, 504, 560, 10 }, 1, BLACK},
        {{ 3100, 398, 500, 150 }, 1, YELLOW},
        {{ -362, 0, 10, 10000 }, 1, ORANGE},
        {{ 1230, 306, 138, 65}, 1, BROWN},
        {{ 400, 350, 100, 200 }, 1, RED},

        // la tour en escalier 
        {{ 4600, 450, 40, 60 }, 1, GRAY},   // marche 1
        {{ 4640, 400, 40, 110 }, 1, GRAY},  // marche 2
        {{ 4680, 350, 40, 160 }, 1, GRAY},  // marche 3
        {{ 4720, 300, 60, 210 }, 1, GRAY},  // sommet de la tour 

        // la colision juste après la tour escaliers 
        {{ 4830, 220, 120, 15 }, 1, GRAY}, 
        {{ 4950, 150, 20, 150 }, 1, GRAY},  
        {{ 4970, 150, 150, 15 }, 1, GRAY}, 
        {{ 5120, 200, 80, 15 }, 1, GRAY},   


        // pente en escaliers un peu comme une descente inclinée
        {{ 5210, 220, 80, 20 }, 1, GRAY},  
        {{ 5290, 260, 80, 20 }, 1, GRAY}, 
        {{ 5370, 300, 80, 20 }, 1, GRAY},
        {{ 5450, 340, 80, 20 }, 1, GRAY},
        {{ 5530, 380, 80, 20 }, 1, GRAY},
        {{ 5610, 420, 80, 20 }, 1, GRAY},
        {{ 5690, 460, 80, 20 }, 1, GRAY},
        {{ 5770, 500, 80, 20 }, 1, GRAY},   
    
        {{ -100, 450, 150, 20 }, 1, GRAY},  // marche 1
        {{ 100, 380, 150, 20 }, 1, GRAY},   // marche 2
        {{ 1450, 250, 100, 20 }, 1, GRAY},  // liaison vers brown
        {{ 2700, 300, 200, 20 }, 1, GRAY},  // entre purple et yellow

        // le saut rouge/marron 
        {{ 6600, 504, 300, 200 }, 1, BLACK},  
        {{ 7050, 504, 500, 200 }, 1, BLACK},  
        {{ 6950, 420, 40, 300 }, 1, MAROON}, 
       

        // Sol gris pour les paliers 
        //{{ 8000, 504, 2000, 200 }, 1, DARKGRAY}, 

        // piliers noirs
        {{ 8200, 0, 100, 400 }, 1, BLACK},  
        {{ 8500, 404, 100, 100 }, 1, BLACK}, //{{ 8500, 0, 100, 400 }, 1, BLACK},  
        {{ 8800, 0, 100, 400 }, 1, BLACK},  
        {{ 9100, 404, 100, 100 }, 1, BLACK},   

        {{ 9400, 400, 120, 30 }, 1, RED},   // marche 1
        {{ 9600, 400, 120, 30 }, 1, RED},   // marche 2
        {{ 9800, 400, 120, 30 }, 1, RED},   // marche 3

        // fin du jeu 
        {{ 10500, 504, 1000, 200 }, 1, DARKGRAY}, 
        {{ 10600, -500, 50, 1000 }, 1, RED},      
        {{ 10650, -500, 10, 1500 }, 1, BLACK}

    };

    int envItemsLength = sizeof(envItems)/sizeof(envItems[0]);

    // initialisation de la camera 
    Camera2D camera = { 0 };
    camera.target = player.position;
    camera.offset = (Vector2){ GetScreenWidth()/2.0f, GetScreenHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;


    // création des valeurs pour l'affichage du background
    Rectangle sourceRecbackG = { 0.0f, 0.0f, backG.width, backG.height };
    Rectangle destRecbackG = {-1500, -260, backG.width, backG.height };
    Vector2 originback = { 50, 100};
    Vector2 originPlayer = { Perso.width/2, Perso.height };

    SetTargetFPS(60);

    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))){
        player.rectP = (Rectangle){ player.position.x - 25, player.position.y - 70, 50.0f, 70.0f };
        float deltaTime = GetFrameTime();

        UpdatePlayer(&player, envItems, envItemsLength, deltaTime);

        if (IsKeyDown(KEY_A)) sourceRecPlayer.width = (float)Perso.width;  // à droite
        else if (IsKeyDown(KEY_D)) sourceRecPlayer.width = (float)-Perso.width; //  à gauche 


        if (IsKeyPressed(KEY_P)){
            if(mort){
                mort = false; pause = false;
                player.position = (Vector2){-300, 500 };
                player.speed = 0;
            } else {
                pause = !pause;
            }
        }

        UpdateCameraCenter(&camera, &player, envItems, envItemsLength, deltaTime, GetScreenWidth(), GetScreenHeight());

        BeginDrawing(); 
            ClearBackground(RAYWHITE);
            BeginMode2D(camera);
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0.0f, WHITE);
                for (int i = 0; i < envItemsLength; i++){
                    DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                DrawRectangleRec(player.rectP, RED);
            EndMode2D();

            
            if(mort){
                player.texture = PersoDeath;
            }
            else if (!player.canJump){
                player.texture = PersoUP ;
            }
            else {
                player.texture = Perso;
            }
            
            DrawTexturePro(player.texture, sourceRecPlayer, destRecPlayer, originPlayer, 0, WHITE);

            // message de mort
            if (mort) {
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){255, 0, 0, 100});
                DrawText("Vous êtes mort", GetScreenWidth()/2 - MeasureText("Vous êtes mort", 40)/2, GetScreenHeight()/2 - 50, 40, WHITE);
                DrawText("Appuyer sur P pour recommencer", GetScreenWidth()/2 - MeasureText("Appuyer sur P pour recommencer", 20)/2, GetScreenHeight()/2 + 10, 20, RAYWHITE);
            }

            if (pause && !mort) {
                 DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 150});
                 DrawText("pause", GetScreenWidth()/2 - MeasureText("pause", 40)/2, GetScreenHeight()/2 - 20, 40, WHITE);
            }

        EndDrawing(); 
    }
  
    if (findujeu && ending){
        findujeu = false;
        ending = true;
        UnloadTexture(Perso);
        UnloadTexture(PersoUP);
        UnloadTexture(PersoDOWN);
        UnloadTexture(PersoDeath);
        UnloadTexture(PersoTaunt);
        return 1;
    }
        
    if (findujeu && gotomenu){
        findujeu = false;
        ending = true;
        UnloadTexture(Perso);
        UnloadTexture(PersoUP);
        UnloadTexture(PersoDOWN);
        UnloadTexture(PersoDeath);
        UnloadTexture(PersoTaunt);
        return 2;
    }
}