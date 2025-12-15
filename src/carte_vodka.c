#include "raylib.h"
#include "raymath.h"
#include "carte_vodka.h"
#include "piege.h"
#include <stddef.h>

#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f

bool mort = false;
bool pause = false;

//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void UpdatePlayer(Player *player, EnvItem *envItems, int envItemsLength, float delta);
void UpdateCameraCenter(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
void UpdateEnvItems(EnvItem item[], struct Piege p[], int decalage, int tailleItems);
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int carte_vodka(){

    bool findujeu = false;
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    //InitWindow(screenWidth, screenHeight, "raylib [core] example - 2d camera platformer");

    int timerMort = 0;

    //chargement des textures
    //Texture2D Perso = LoadTexture("./image/carte_vodka/canard/canard_1.png");

    Texture2D Perso = LoadTexture("./image/carte_vodka/canard/canard_1.png");
    Texture2D PersoDeath = LoadTexture("./image/carte_vodka/canard/canard_4.png");
    Texture2D PersoAnge = LoadTexture("./image/carte_vodka/canard/canard_6.png");

    Texture2D PersoDOWN = LoadTexture("./image/carte_vodka/canard/canard_3.png");
    Texture2D PersoUP = LoadTexture("./image/carte_vodka/canard/canard_2.png");
    Texture2D PersoTaunt = LoadTexture("./image/carte_vodka/canard/canard_5.png");

    Texture2D backG = LoadTexture("./image/carte_vodka/parallax_industrial_ani.png"); // 1 cube de 32 pixel <=> 64 pixel
    //Texture2D backG = LoadTexture("./image/parallax_industrial_ani_numeros texture.png"); // 1 cube de 32 pixel <=> 64 pixel

    Texture2D invisible = LoadTexture("./image/piege/blank.png");

    Texture2D russian = LoadTexture("./image/piege/russian.png");
    Rectangle sourceRecRussian = {0.0f, 0.0f, russian.width, russian.height};

    Texture2D platforme320x32 = LoadTexture("./image/piege/platforme320x32.png");
    Rectangle sourceRecP1 = {0.0f, 0.0f, platforme320x32.width, platforme320x32.height};

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { screenWidth/2.0f, screenHeight/1.58f, Perso.width, Perso.height };
    Rectangle destRecPlayerUP = { screenWidth/2.0f, screenHeight/1.332f, Perso.width, Perso.height };
    Rectangle destRecPlayerDown = { screenWidth/2.0f, screenHeight/2.15f, Perso.width, Perso.height };
    Vector2 originPlayer = { Perso.width/2, Perso.height };

    //création des valeurs pour l'affichage des pièges
    //Rectangle rectpiegeN1 = {288,334,64,64}

    //les valeur du personnage sont initialisé
    Player player = { 0 };
    player.position = (Vector2){ 150, 500 };
    player.texture = Perso;
    player.speed = 0;
    player.canJump = false;
    player.canX_L = false;
    player.canX_R = false;
    player.cameraPlayerACT = destRecPlayer;
    player.cameraPlayer = destRecPlayer;
    player.cameraPlayerUP = destRecPlayerUP;
    player.cameraPlayerDOWN = destRecPlayerDown;
    player.cameraPlayerActAnge = destRecPlayer;

    //les valeur des pièges sont initialisé
    struct Piege envPieges[] = {
        //{idpiege, actif, termine, zoneAffichageOriginel, zoneAffichageActuelle, blocking, speedx, texture, positionItem, cheminLineaire, rectColition}
        {1, false, false, {352,334,640,64},{352,334,640,64}, 3, {0,0}, platforme320x32, 21, {0,0}, {0,0}, {352,334,640,64}, sourceRecP1},
        {2, false, false, {632,334,100,100},{632,334,100,100}, 4, {200,0}, russian, 22, {100,0}, {0,0}, {642,334,85,85}, sourceRecRussian},
        {2, false, false, {932,334,100,100},{932,334,100,100}, 4, {300,0}, russian, 23, {200,0}, {0,0}, {942,334,85,85}, sourceRecRussian}
        //ATTENTION à créer le envitems associer
    };

    int envPiegesLength = sizeof(envPieges)/sizeof(envPieges[0]);

    //positionnement des colitions (se sont des rectangles)
    // il faut que ce soit bien ordonnée c'est à dire :
    // d'abord toute les colitions normal
    // ensuit tout les piege DANS LE MÊME ORDRE que dans envPieges
    EnvItem envItems[] = {
        {{ -410, 526, 10000, 200 }, 1, BLANK },
        {{ 928, 398, 192, 140 }, 1, GRAY },
        {{ 13, 305, 292, 1 }, 1, GRAY },
        {{ 115, 65, 92, 260 }, 1, GRAY },
        {{ 288, 462, 192, 1 }, 1, GRAY },
        {{ 1504, 398, 192, 1 }, 1, GRAY },
        {{ -362, 0, 10, 10000 }, 1, GRAY },
        {{ 1248, 206, 128, 70 }, 1, GRAY },
        {{ 1184, 270, 256, 64 }, 1, GRAY },
        {{ 1504, 398, 192 ,1 }, 1, GRAY},
        {{ 1504, 142, 64 ,192 }, 1, GRAY},
        {{ 1760, 462, 192 ,1 }, 1, GRAY},
        {{ 2016, 334, 192 ,128 }, 1, GRAY},
        {{ 2336, 206, 192 ,128 }, 1, GRAY},
        {{ 2784, 270, 192 ,260 }, 1, GRAY},
        {{ 3232, 270, 64 ,1 }, 1, GRAY},
        {{ 3488, 206, 64 ,1 }, 1, GRAY},
        {{ 3680, 142, 64 ,1 }, 1, GRAY},
        {{ 3808, 14, 64 ,1 }, 1, GRAY},
        {{ 4000, -114, 1280 ,128 }, 1, GRAY},
        {{ 3744, 462, 10000 ,80 }, 1, BLACK},
        {envPieges[0].rectColition, envPieges[0].blocking, GRAY},
        {envPieges[1].rectColition, envPieges[1].blocking, GRAY},
        {envPieges[2].rectColition, envPieges[2].blocking, GRAY}
    };
    int envItemsLength = sizeof(envItems)/sizeof(envItems[0]);

    //initialisation de la caméra
    Camera2D camera = { 0 };
    camera.target = player.position;
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    
    //création des valeurs pour l'affichage du background
    Rectangle sourceRecbackG = { 0.0f, 0.0f, backG.width, backG.height };
    Rectangle destRecbackG = { -750, -718, backG.width*2, backG.height*2 };
    Vector2 originback = { 50, 100};


    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!findujeu){
        // Update
        //----------------------------------------------------------------------------------

        // Mise à jour du rectangle rouge par rapport à la position actuelle du joueur
        player.rectP = (Rectangle){ player.position.x - 21, player.position.y - 65, 45.0f, 65.0f };


        float deltaTime = GetFrameTime();

        UpdatePlayer(&player, envItems, envItemsLength, deltaTime);
        UpdatePlatformeMobile(&(envPieges[0]), envItems, G, deltaTime, IsKeyPressed(KEY_T));
        UpdatePoursuivant(&(envPieges[1]), envItems, G, deltaTime, IsKeyPressed(KEY_Y));
        UpdatePoursuivant(&(envPieges[2]), envItems, G, deltaTime, IsKeyPressed(KEY_Y));

        camera.zoom += ((float)GetMouseWheelMove()*0.05f);

        if (camera.zoom > 3.0f) camera.zoom = 3.0f;
        else if (camera.zoom < 0.25f) camera.zoom = 0.25f;

        if (IsKeyPressed(KEY_Z))
        {
            mort = false;
            pause = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ 150, 500 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pause = ! pause;
            if(mort){
                mort = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pause){
                pause = ! pause;
                mort = false;
                findujeu = true;
            }
        }

        // Call camera
        UpdateCameraCenter(&camera, &player, envItems, envItemsLength, deltaTime, screenWidth, screenHeight);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(LIGHTGRAY);

            BeginMode2D(camera);
                //DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);
                
                //draw tout les elements immobiles
                for (int i = 0; i < envItemsLength; i++) {
                        DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                DrawRectangleRec(player.rectP, RED);
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);
                
                //draw tout les elements mobiles
                for (int i = 0; i < envPiegesLength; i++) {
                    if (envPieges[i].blocking >= 3) {
                        DrawTexturePro(envPieges[i].texture, envPieges[i].sourcePiege, envPieges[i].zoneAffichageActuelle, envPieges[i].positionIni, 0, WHITE);
                    }
                }

                //DrawCircleV(player.position, 5.0f, GOLD);
                

            EndMode2D();

            if(mort){
                player.texture=PersoDeath;
            }
            else if (IsKeyDown(KEY_W)) {
                player.texture = PersoUP;
            }
            else if (IsKeyDown(KEY_S)) {
                player.texture = PersoDOWN;
            }
            else if (IsKeyDown(KEY_E)) {
                player.texture = PersoTaunt;
            }
            else {
                player.texture = Perso;
            }

            if (IsKeyDown(KEY_D) && !mort) {
                sourceRecPlayer.width = -Perso.width;
            }
            else if (IsKeyDown(KEY_A) && !mort) {
                sourceRecPlayer.width = Perso.width;
            }

            DrawTexturePro(player.texture, sourceRecPlayer, player.cameraPlayerACT, originPlayer, 0, WHITE);
            
            if (mort){
                DrawTexturePro(PersoAnge, sourceRecPlayer, player.cameraPlayerActAnge, originPlayer, 0, WHITE);
            }
            else {
                timerMort = 0;
            }

            if (pause)
            {// idee : quand mort l'ecran ne bouge plus sauf le perso qui saute et fini dans les meandre du neant
                if (player.speed>0 && !mort){
                    player.speed = 0;
                }
                else if (timerMort < 3) {
                    timerMort += 1;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timerMort < 6) {
                    timerMort += 1;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 4;
                }
                else if (timerMort < 9) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 6;
                }
                else if (timerMort < 12) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 8;
                }
                else if (timerMort < 15) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 6;
                }
                else if (timerMort < 18) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 4;
                }
                else if (timerMort < 21) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timerMort < 24) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 12;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timerMort < 27) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 15;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timerMort < 45) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 19;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timerMort < 300) {
                    timerMort += 1;
                    player.cameraPlayerActAnge.y -= 3;
                }
                
                

                // Rectangle semi-transparent pour estomper le jeu
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 100});

                // Texte "PAUSE"
                DrawText("PAUSE",
                screenWidth/1.5 - MeasureText("PAUSE", 40)/3,
                screenHeight/3 - 20,
                40, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur P pour reprendre",
                screenWidth/2 - MeasureText("Appuyez sur P pour reprendre", 20)/2,
                screenHeight/3 + 20,
                20, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur F pour fin",
                screenWidth/2 - MeasureText("Appuyez sur F pour fin", 20)/2,
                screenHeight/2.5 + 20,
                20, WHITE);


            }

            if(mort){
                player.texture=PersoDeath;
            }
            else {
                player.texture=Perso;
            }

            //DrawTexturePro(player.texture, sourceRecPlayer, destRecPlayer, originPlayer, 0, WHITE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    findujeu = false;
    UnloadTexture(Perso);
    UnloadTexture(PersoUP);
    UnloadTexture(PersoDOWN);
    UnloadTexture(PersoDeath);
    UnloadTexture(PersoTaunt);

    //CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    
    return 0;
}

void UpdatePlayer(Player *player, EnvItem *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_A) && player->canX_L && !pause) player->position.x -= PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_D) && player->canX_R && !pause) player->position.x += PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_SPACE) && player->canJump && !pause)
    {
        player->speed = -PLAYER_JUMP_SPD;
        player->canJump = false;
    }
    for (int i = 0; i < envItemsLength; i++)
    {
        Vector2 *p = &(player->position);
        EnvItem *ei = envItems + i;
        if((ei->blocking == 2 || ei->blocking == 4) && (CheckCollisionRecs(ei->rect,player->rectP) ||(ei->blocking &&
            ei->rect.x <= p->x + 20 &&
            ei->rect.x + ei->rect.width >= p->x  - 20 &&
            ei->rect.y >= p->y &&
            ei->rect.y <= p->y + player->speed*delta))){

            mort = true;
            pause = true;
            break;
        }
    }

    //colition vertical
    bool hitObstacleY = false;
    for (int i = 0; i < envItemsLength; i++)
    {
        EnvItem *ei = envItems + i;
        Vector2 *p = &(player->position);
        if ((ei->blocking < 4)&&
            ei->rect.x <= p->x + 20 &&
            ei->rect.x + ei->rect.width >= p->x  - 20 &&
            ei->rect.y >= p->y &&
            ei->rect.y <= p->y + player->speed*delta)
        {
            hitObstacleY = true;
            player->speed = 0.0f;
            p->y = ei->rect.y;
            break;
        }
    }

    if (!hitObstacleY)
    {
        player->position.y += player->speed*delta;
        player->speed += G*delta;
        player->canJump = false;
    }
    else player->canJump = true;

    //colition horizontale droite
    bool hitObstacleX_R = false;
    float nextX = player->position.x + PLAYER_HOR_SPD * delta;
    for (int i = 0; i < envItemsLength; i++)
    {
        EnvItem *ei = &envItems[i];
        if (!(ei->blocking < 4)) continue;

        // Overlap vertical entre joueur et bloc
        bool overlapY =
            player->position.y < ei->rect.y + ei->rect.height &&
            player->position.y + 20 > ei->rect.y;

        if (!overlapY) continue;

        // Collision vers la droite
        if (player->position.x + 20 <= ei->rect.x &&
            nextX + 20 > ei->rect.x)
        {
            hitObstacleX_R = true;
            player->position.x = ei->rect.x - 20;
            break;
        }
    }
    player->canX_R = !hitObstacleX_R;

    //colition horizontale gauche
    bool hitObstacleX_L = false;
    nextX = player->position.x - PLAYER_HOR_SPD * delta;
    for (int i = 0; i < envItemsLength; i++)
    {
        EnvItem *ei = &envItems[i];
        if (!(ei->blocking < 4)) continue;

        bool overlapY =
            player->position.y < ei->rect.y + ei->rect.height &&
            player->position.y + 20 > ei->rect.y;

        if (!overlapY) continue;

        // Collision vers la gauche
        if (player->position.x - 20 >= ei->rect.x + ei->rect.width &&
            nextX - 20 < ei->rect.x + ei->rect.width)
        {
            hitObstacleX_L = true;
            player->position.x = ei->rect.x + ei->rect.width + 20;
            break;
        }
    }
    player->canX_L = !hitObstacleX_L;
}

void UpdateCameraCenter(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height)
{
    if (IsKeyDown(KEY_W) && IsKeyDown(KEY_Q) && !mort) {
        player->cameraPlayerACT = player->cameraPlayerUP;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-150;
    }
    else if (IsKeyDown(KEY_S) && IsKeyDown(KEY_Q) && !mort) {
        player->cameraPlayerACT = player->cameraPlayerDOWN;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y+20;
    }
    else if (!mort){
        player->cameraPlayerACT = player->cameraPlayer;
        player->cameraPlayerActAnge = player->cameraPlayer;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-80;
    }
}

/*void UpdateEnvItems(EnvItem item[], struct Piege p[], int tailleItems){
    for (int i = 0 ; i < tailleItems; i++) {
        if (item[i].blocking >= 3) {
            item[i].rect.y = p[p->positionItem].zoneAffichageActuelle.y;
        }
    }
}*/

// if (map_choice == Duck){carte_vodka();}