#include "raylib.h"
#include "raymath.h"
#include "carte_squidgame.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

bool mortSquid = false;
bool pauseSquid = false;
bool niveau_completerSquid = false;


// ajouter un obsatcle ou on doit y passer par en dessous 
#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f

#define HELICO 0
#define PlateformeTomb 1
#define Poursuivant 2
#define Pique 3
#define BallDemolition 4
#define LiquideTueur 5


int carte_squidGame(int nbJoueur){

    Vector2 origine = {0,0};
    mortSquid = false;
    pauseSquid = false;
    niveau_completerSquid = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;
    int timerFin = 0 ;

    const int screenWidth = 800;
    const int screenHeight = 600;

    Music map_SG_sound = LoadMusicStream("./Sound/Squidgame_music.mp3");   // Load map_SquidGame music
    // Textures du perso 
    Texture2D Perso = LoadTexture("image/SquidGameImages/squigameperso.png");
    Texture2D PersoDOWN = LoadTexture("image/SquidGameImages/squigameperso.png"); // quand il regarde en bas
    Texture2D PersoUP = LoadTexture("image/SquidGameImages/squidsaute.png"); 
    Texture2D PersoDeath = LoadTexture("image/SquidGameImages/squidmort.png"); // mortSquid 
    Texture2D PersoTaunt = LoadTexture("image/SquidGameImages/squigameperso.png"); // la provocation quand mon perso gagne 
    Texture2D PersoDos = LoadTexture("image/SquidGameImages/persodos.png");// Perso Dos

    Texture2D PoupeeProfile = LoadTexture("image/SquidGameImages/poupeeprofilegem.png");
    Texture2D invisible = LoadTexture("./image/piege/blank.png");
    Texture2D backG = LoadTexture("image/SquidGameImages/fondMapsquid.png");

    // textures des pieges 
    Texture2D pique = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecPique = {0.0f, 0.0f, pique.width, pique.height};

    Texture2D pique2 = LoadTexture("image/piege/picenvers.png");
    Rectangle sourceRecPique2 = {0.0f, 0.0f, 75.0f, pique2.height};


    Texture2D platformetombante = LoadTexture("image/piege/rougeplatf.png"); 
    Rectangle sourceRecPlat = {0.0f, 0.0f, platformetombante.width, platformetombante.height};

    Texture2D poursuivant = LoadTexture("image/SquidGameImages/suivantsquid.png"); 
    Rectangle sourceRecpoursuivant = {0.0f, 0.0f, poursuivant.width, poursuivant.height};

    Texture2D poursuivant2 = LoadTexture("image/SquidGameImages/suivantvert.png"); 
    Rectangle sourceRecpoursuivant2 = {0.0f, 0.0f, poursuivant2.width, poursuivant2.height};

    Texture2D poursuivant3 = LoadTexture("image/SquidGameImages/suivantjaune.png"); 
    Rectangle sourceRecpoursuivant3 = {0.0f, 0.0f, poursuivant3.width, poursuivant3.height};

    
   
    Texture2D BallDemilitionTexture = LoadTexture("./image/piege/BallDemolition.png");
    Rectangle sourceBallDemilition = {0.0f, 0.0f, BallDemilitionTexture.width, BallDemilitionTexture.height};    

    //Game boutons 
    Texture2D Bouton_PauseSG = LoadTexture("image/SquidGameImages/pause_squid.png");
    Texture2D Bouton_Music = LoadTexture("image/SquidGameImages/music_squid.png");
    Texture2D Bouton_Menu = LoadTexture("image/SquidGameImages/menu_squid.png");

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)Bouton_Menu.height;
    Rectangle MenusourceRec = { 0, 0, (float)Bouton_Menu.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)Bouton_Music.height;
    Rectangle MsourceRec = { 0, 0, (float)Bouton_Music.width, MframeHeight };

    // Define frame rectangle for drawing pauseHorror button
    float PframeHeight = (float)Bouton_PauseSG.height;
    Rectangle PsourceRec = { 0, 0, (float)Bouton_PauseSG.width, PframeHeight };

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { GetScreenWidth()/2.0f, GetScreenHeight()/1.58f, Perso.width, Perso.height };

    Rectangle MbtnBounds = { screenWidth - Bouton_Music.width, screenHeight - Bouton_Music.height, (float)Bouton_Music.width, MframeHeight }; // Music Button
    Rectangle MenubtnBounds = { Bouton_Menu.width, screenHeight - Bouton_Menu.height, (float)Bouton_Menu.width, MenuframeHeight }; // Menu Button
    Rectangle PbtnBounds = { 0.0f, screenHeight - Bouton_PauseSG.height, (float)Bouton_PauseSG.width, PframeHeight }; // pauseHorror Game Button

    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int PbtnState = 0;               // pauseHorror Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // pauseHorror Button action should be activated

    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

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

    // Tableau des pieges 

    struct Piege envPieges[] = {
       /*0*/{Pique, false, false, {2000,492,240,34},{2000,492,140,34}, 2, {0,0}, pique, 42, {0,0}, origine, {2000,492,140,34}, sourceRecPique, NULL },
      /*1*/ {Pique, false, false, {2147,492,240,34},{2147,492,140,34}, 2, {0,0}, pique, 43, {0,0}, origine, {2147,492,140,34}, sourceRecPique, NULL },
      /*2*/ {Pique, false, false, {2295,492,240,34},{2295,492,140,34}, 2, {0,0}, pique, 44, {0,0}, origine, {2295,492,140,34}, sourceRecPique, NULL },
      /*3*/ {Pique, false, false, {2442,492,240,34},{2442,492,140,34}, 2, {0,0}, pique, 45, {0,0}, origine, {2442,492,140,34}, sourceRecPique, NULL },
      /*4*/ {Pique, false, false, {2589,492,240,34},{2589,492,140,34}, 2, {0,0}, pique, 46, {0,0}, origine, {2589,492,140,34}, sourceRecPique, NULL },
      /*5*/ {Pique, false, false, {2736,492,240,34},{2736,492,140,34}, 2, {0,0}, pique, 47, {0,0}, origine, {2736,492,140,34}, sourceRecPique, NULL },
      /*6*/ {PlateformeTomb, false, false, {100,350,127,20},{100,350,127,20}, 3, {0,0}, platformetombante, 48, {0,0}, origine, {100,350,127,20}, sourceRecPlat, NULL },
      /*7*/ {Pique, false, false, {2878,492,240,34},{2878,492,140,34}, 2, {0,0}, pique, 49, {0,0}, origine, {2878,492,140,34}, sourceRecPique, NULL },
      /*8*/ {BallDemolition, false, false, {1530,-60,85,85},{1580,-60,85,85}, 4, {2.5f,0}, BallDemilitionTexture, 50, {300.0f, 0.0f}, {1270, 0}, {1535,-55,75,75}, sourceBallDemilition, NULL }, 
      /*9*/ {Poursuivant, false, false, {3900,504,100,100},{3900,504,100,100}, 4, {200,0}, poursuivant, 51, {250,504}, origine, {3910,504,85,85}, sourceRecpoursuivant, NULL },
      /*10*/ {PlateformeTomb, false, false, {7800,350,127,20},{7800,350,127,20}, 3, {0,0}, platformetombante, 52, {0,0}, origine, {7800,350,127,20}, sourceRecPlat, NULL },
      /*11*/ {Pique, false, false, {7700,492,290,34},{7700,492,290,34}, 2, {0,0}, pique, 53, {0,0}, origine, {7700,492,290,34}, sourceRecPique, NULL },
      /*12*/ {Pique, false, false, {100,492,240,34},{100,492,140,34}, 2, {0,0}, pique, 54, {0,0}, origine, {100,492,140,34}, sourceRecPique, NULL },
      /*13*/ {Poursuivant, false, false, {6990,504,100,100},{6990,504,100,100}, 4, {100,0}, poursuivant2, 55, {220,504}, origine, {7000,504,85,85}, sourceRecpoursuivant2, NULL },
      /*14*/ {Poursuivant, false, false, {1340,504,100,100},{1340,504,100,100}, 4, {200,0}, poursuivant3, 56, {250,504}, origine, {1350,504,85,85}, sourceRecpoursuivant3, NULL }
      
      
    };
    
    int envPiegesLength = sizeof(envPieges)/sizeof(envPieges[0]);


    //positionnement des colisions pour le back ground 
    EnvItem envItems[] = { // vert, rouge, gold, bleu 
        {{ -1500, 504, 13000, 200 }, 1, BLANK}, // les deux premieres (x,y)-> les points à partir desquels je dessine  les deux derniers -> longueur vers la droite et largeur vers le bas 
        {{ 928, 410, 192, 140 }, 1, BLUE}, // 1er bleu  // 398
        {{ 2000, 424, 150, 20 }, 1, GOLD}, // 2 eme Gold 
        {{ 2200, 344, 150, 20 }, 1, BLUE}, // 2 eme Blue 
        {{ 2400, 264, 150, 20 }, 1, DARKGREEN}, // 3 ème vert 
        {{ 2600, 184, 150, 20 }, 1, RED}, // 3 ème rouge
        {{ 2000, 504, 900, 10 }, 1, BLANK}, //560 // le noir 
        {{ 3100, 398, 500, 150 }, 1, BLUE}, // 3ème blue 
        {{ -362, 0, 10, 10000 }, 1, BLANK}, // -362
        {{ 1230, 306, 138, 65}, 1, DARKGREEN}, // 2ème vert 
        {{ 363, 450, 100, 100 }, 1, GOLD}, // 1er gold 

        // la tour en escalier 
        {{ 4680, 450, 40, 60 }, 1, DARKGREEN},   // marche 1
        {{ 4720, 400, 40, 110 }, 1, DARKGREEN},  // marche 2
        {{ 4760, 350, 40, 160 }, 1, DARKGREEN},  // marche 3
        {{ 4800, 300, 60, 210 }, 1, DARKGREEN},  // sommet de la tour 

        // la colision juste après la tour escaliers 
        {{ 4880, 220, 120, 20 }, 1, RED}, 
        {{ 5000, 150, 20, 155 }, 1, RED},  
        {{ 5020, 150, 150, 20 }, 1, RED}, 
       


        // pente en escaliers un peu comme une descente inclinée
        {{ 5210, 220, 80, 20 }, 1, GOLD},  
        {{ 5290, 260, 80, 20 }, 1, DARKGREEN}, 
        {{ 5370, 300, 80, 20 }, 1, GOLD},
        {{ 5450, 340, 80, 20 }, 1, DARKGREEN},
        {{ 5530, 380, 80, 20 }, 1, GOLD},
        {{ 5610, 420, 80, 20 }, 1, DARKGREEN},
        {{ 5690, 460, 80, 20 }, 1, GOLD},
        {{ 5770, 500, 80, 20 }, 1, DARKGREEN},   
    
        {{ -100, 450, 127, 20 }, 1, DARKGREEN},  // marche 1 // 1er vert 
        {{ 1450, 250, 100, 20 }, 1, RED},  //  2ème Rouge 
        {{ 2700, 300, 200, 20 }, 1, GOLD},  // 3ème gold 

        // le saut poupée
        {{ 6050, 420, 40, 300 }, 1, BLANK}, 

        // gros piliers de fin 
        {{ 6400, 0, 100, 400}, 1, BLUE},   //8200
        {{ 6700, 410, 100, 100 }, 1, DARKGREEN},  //8500
        {{ 7000, 0, 100, 400}, 1, RED},   //8800
        {{ 7300, 410, 100, 100}, 1, GOLD},   //9100

        {{ 7650, 400, 120, 30 }, 1, BLUE},   // marche 1 // 9400
        {{ 7800, 400, 120, 30 }, 1, BLANK},   // marche 2 //9600 // darkgreen
        {{ 8000, 400, 120, 30 }, 1, GOLD},   // marche 3     //9800 
        
        {{ 8643, 480, 120, 30 }, 1, BLANK}, 
        {{ 8733, 425, 120, 90 }, 1, BLANK}, 
        {{ 8823, 376, 120, 120 }, 1, BLANK},
        {{ 8913, 330, 210, 160 }, 1, BLANK},

        // fin du jeu    
        {{ 9165, -500, 10, 1500 }, 1, BLANK},

        {envPieges[0].rectColition, envPieges[0].blocking, BLANK},
        {envPieges[1].rectColition, envPieges[1].blocking, BLANK},
        {envPieges[2].rectColition, envPieges[2].blocking, BLANK},
        {envPieges[3].rectColition, envPieges[3].blocking, BLANK},
        {envPieges[4].rectColition, envPieges[4].blocking, BLANK},
        {envPieges[5].rectColition, envPieges[5].blocking, BLANK},
        {envPieges[6].rectColition, envPieges[6].blocking, BLANK},
        {envPieges[7].rectColition, envPieges[7].blocking, BLANK},
        {envPieges[8].rectColition, envPieges[8].blocking, BLANK},
        {envPieges[9].rectColition, envPieges[9].blocking, BLANK},
        {envPieges[10].rectColition, envPieges[10].blocking, BLANK},
        {envPieges[11].rectColition, envPieges[11].blocking, BLANK},
        {envPieges[12].rectColition, envPieges[12].blocking, BLANK}, 
        {envPieges[13].rectColition, envPieges[13].blocking, BLANK},
        {envPieges[14].rectColition, envPieges[14].blocking, BLANK}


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

    int countclick_squid = 0; //On va l'utiliser pour compter le nb de fois ou on a click sur le bouton music

    PlayMusicStream(map_SG_sound); //Starts playing the music

    SetTargetFPS(60);

    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))){

        UpdateMusicStream(map_SG_sound);

        player.rectP = (Rectangle){ player.position.x - 25, player.position.y - 70, 50.0f, 70.0f };
        float deltaTime = GetFrameTime();

        mousePoint = GetMousePosition();
        
        MbtnAction = false;
        MenubtnAction = false;
        PbtnAction = false;

        UpdatePlayerSquid(&player, envItems, envItemsLength, deltaTime);
        UpdatePlatformeMobile(player, &(envPieges[6]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdateBallDemolition(player, &(envPieges[8]), envItems, IsKeyPressed(KEY_I), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[9]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePlatformeMobile(player, &(envPieges[10]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[13]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[14]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        


        if (IsKeyDown(KEY_A)) sourceRecPlayer.width = (float)Perso.width;  // à droite
        else if (IsKeyDown(KEY_D)) sourceRecPlayer.width = (float)-Perso.width; //  à gauche 


        if (IsKeyPressed(KEY_Z))
        {
            mortSquid = false;
            pauseSquid = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ -300, 500 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pauseSquid = !pauseSquid;
            if(mortSquid){
                mortSquid = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ -300, 500 };
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pauseSquid){
                pauseSquid = ! pauseSquid;
                mortSquid = false;
                findujeu = true;
                ending = true;
            }
        }

        // Check Music button state
        if (CheckCollisionPointRec(mousePoint, MbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                MbtnState = 2;
                countclick_squid++;
            }
            else MbtnState = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
        }
            else MbtnState = 0;
                
        // Check Menu button state
        if (CheckCollisionPointRec(mousePoint, MenubtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MenubtnState = 2;
            else MenubtnState = 1;
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MenubtnAction = true;
        }
        else MenubtnState = 0;

        // Check pauseHorror button state
        if (CheckCollisionPointRec(mousePoint, PbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) PbtnState = 2;
            else PbtnState = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) PbtnAction = true;
        }
        else PbtnState = 0;

        // Calculate music button frame rectangle to draw depending on button state
        MsourceRec.y = MbtnState*MframeHeight;
        // Calculate menu button frame rectangle to draw depending on button state
        MenusourceRec.y = MenubtnState*MenuframeHeight;
        // Calculate exit game button frame rectangle to draw depending on button state
        PsourceRec.y = PbtnState*PframeHeight;

        if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
        {
            if(mortSquid){
                mortSquid = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ -300, 500 };
            }
            pauseSquid = !pauseSquid;
            mortSquid = false;
            findujeu = true;
            gotomenu = true;

        }

        if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
        {
            pauseSquid = !pauseSquid;
            if(mortSquid){
                mortSquid = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ -300, 500 };
            }
        }

        if ((CheckCollisionPointRec(mousePoint, MbtnBounds))&&(MbtnState == 2))
        {
            if(countclick_squid % 2 != 0){
                StopMusicStream(map_SG_sound);
            }else{
                PlayMusicStream(map_SG_sound);
            }
        }


        UpdateCameraCenterSquid(&camera, &player, envItems, envItemsLength, deltaTime, GetScreenWidth(), GetScreenHeight());

        BeginDrawing(); 
            ClearBackground(RAYWHITE);
            BeginMode2D(camera);
                DrawRectangleRec(player.rectP, RED);
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0.0f, WHITE);
                for (int i = 0; i < envItemsLength; i++){
                    DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                //draw tout les pieges
                for (int i = 0; i < envPiegesLength; i++) {
                    if (envPieges[i].idpiege == BallDemolition ) {
                        Vector2 pb = {
                            envPieges[i].zoneAffichageActuelle.x + envPieges[i].zoneAffichageActuelle.width/2, 
                            envPieges[i].zoneAffichageActuelle.y + envPieges[i].zoneAffichageActuelle.width/2
                        };
                        DrawLineEx(envPieges[i].positionIni, pb, 3.5f, DARKGRAY);
                        DrawTexturePro(envPieges[i].texture, envPieges[i].sourcePiege, envPieges[i].zoneAffichageActuelle, origine, 0, WHITE);
                    }
                    else {
                        DrawTexturePro(envPieges[i].texture, envPieges[i].sourcePiege, envPieges[i].zoneAffichageActuelle, envPieges[i].positionIni, 0, WHITE);
                    }
                }

                //afichage liquide tueur
                for (int i = 0 ; i < envPiegesLength; i++) {
                    struct Piege p = envPieges[i];
                     if (p.idpiege == LiquideTueur && p.actif) {
                        UpdateLiquideTueur_Draw(p.liquideBuffer);
                    }
                }

           
            DrawTexture(PoupeeProfile, 6015, 420, WHITE);
            EndMode2D();

            
            if(mortSquid){
                player.texture = PersoDeath;
            }
            else if (niveau_completerSquid){
                player.texture = PersoDos ;
            }
            else if (!player.canJump){
                player.texture = PersoUP ;
            }
            else {
                player.texture = Perso;
            }
            
            DrawTexturePro(player.texture, sourceRecPlayer, destRecPlayer, originPlayer, 0, WHITE);

            if (pauseSquid){// idee : quand mortSquid l'ecran ne bouge plus sauf le perso qui saute et fini dans les meandre du neant
                if (player.speed>0 && !mortSquid){
                    player.speed = 0;
                }

                // Rectangle semi-transparent pour estomper le jeu
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 100});

                // Texte "PAUSE"
                DrawText("PAUSESQUID",
                GetScreenWidth()/2 - MeasureText("PAUSESQUID", 60)/2,
                GetScreenHeight()/3.5 - 20,
                60, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur P pour reprendre",
                GetScreenWidth()/2 - MeasureText("Appuyez sur P pour reprendre", 20)/2,
                GetScreenHeight()/3 + 20,
                20, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur F pour fin",
                GetScreenWidth()/2 - MeasureText("Appuyez sur F pour fin", 20)/2,
                GetScreenHeight()/2.5 + 20,
                20, WHITE);

            }

            //add music button
            DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
            if (MbtnState == 1)
            {
               DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, MAROON); // Draw button frame
            }

            //add menu button
            DrawTextureRec(Bouton_Menu, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
            if (MenubtnState == 1)
            {
                DrawTextureRec(Bouton_Menu, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, MAROON); // Draw button frame
            }
            
            //add pauseHorror button
            DrawTextureRec(Bouton_PauseSG, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
            if (PbtnState == 1)
            {
                DrawTextureRec(Bouton_PauseSG, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, MAROON); // Draw button frame
            }

            if (CheckCollisionRecs(player.rectP, envItems[41].rect)){
                niveau_completerSquid = true ;
            }
        
            if (niveau_completerSquid){
                player.speed = 0 ;
                if (timerFin < 70){
                    timerFin += 1;
                    player.position.y -= 2;
                }
                else if (timerFin < 270) {
                    timerFin += 1;
                    // Texte "VICTOIRE"
                    DrawText("VICTOIRE",
                    GetScreenWidth()/2 - MeasureText("VICTOIRE", 60)/2,
                    GetScreenHeight()/3.5 - 20,
                    60, WHITE);
                }
                else {
                    findujeu = true ;
                    gotomenu = true ;
                }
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

    UnloadTexture(Perso);
    UnloadTexture(PersoUP);
    UnloadTexture(PersoDOWN);
    UnloadTexture(PersoDeath);
    UnloadTexture(PersoTaunt);
    UnloadTexture(PersoDos);
    UnloadTexture(Bouton_Menu);
    UnloadTexture(Bouton_Music);
    UnloadTexture(Bouton_PauseSG);
    UnloadTexture(backG);
    UnloadTexture(PoupeeProfile);
    UnloadMusicStream(map_SG_sound);

}

void UpdatePlayerSquid(Player *player, EnvItem *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_A) && player->canX_L && !pauseSquid && !niveau_completerSquid) player->position.x -= PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_D) && player->canX_R && !pauseSquid && !niveau_completerSquid) player->position.x += PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_SPACE) && player->canJump && !pauseSquid && !niveau_completerSquid)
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

            mortSquid = true;
            pauseSquid = true;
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

void UpdateCameraCenterSquid(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height)
{
    if (IsKeyDown(KEY_W) && IsKeyDown(KEY_Q) && !mortSquid) {
        player->cameraPlayerACT = player->cameraPlayerUP;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-150;
    }
    else if (IsKeyDown(KEY_S) && IsKeyDown(KEY_Q) && !mortSquid) {
        player->cameraPlayerACT = player->cameraPlayerDOWN;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y+20;
    }
    else if (!mortSquid){
        player->cameraPlayerACT = player->cameraPlayer;
        player->cameraPlayerActAnge = player->cameraPlayer;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-80;
    }
}