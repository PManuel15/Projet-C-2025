#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include "raymath.h"
#include "carte_Polytech.h"
#include <stdlib.h>
#include "liquidetueurs.h"


#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f

#define HELICO 0
#define PlateformeTomb 1
#define Poursuivant 2
#define Pique 3
#define BallDemolition 4
#define LiquideTueur 5

bool mortPolytech = false;
bool pausePolytech = false;
bool victoirePolytech = false;


// definition des structs personnages 
// definition du pour le background 


// Declaration des têtes de fonctions
void UpdateCameraCenterPolytech(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
void UpdatePlayerPolytech(Player *player, EnvItem *envItems, int envItemsLength, float delta);

int carte_Polytech(int nbJoueur){

    Vector2 origine = {0,0};
    mortPolytech = false;
    pausePolytech = false;
    victoirePolytech = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;

    int timerFin = 0;
    
    const int screenWidth = 800;
    const int screenHeight = 600;

    Music map_Polytech_sound = LoadMusicStream("./Sound/Polytech_song.mp3");   // Load map_Polytech music
    // chargement des textures pour le background et pour le joueur 
    Texture2D Perso = LoadTexture("image/mapPolytech/dragon_popo.png");
    Texture2D PersoDOWN = LoadTexture("image/mapPolytech/dragon_popo.png");
    Texture2D PersoUP = LoadTexture("image/mapPolytech/dragon_vole.png");
    Texture2D PersoDeath = LoadTexture("image/mapPolytech/dragon_mort.png");
    Texture2D PersoTaunt = LoadTexture("image/mapPolytech/dragon_popo.png");

    Texture2D backG = LoadTexture("image/mapPolytech/mapPopofinal2.png");
    Texture2D fireworks = LoadTexture("image/mapPolytech/fireworks.png");

    //Texture des pièges
    Texture2D russian = LoadTexture("./image/piege/piegesujet.png");
    Rectangle sourceRecRussian = {0.0f, 0.0f, russian.width, russian.height};

    Texture2D windows = LoadTexture("./image/piege/piegewindows.png");
    Rectangle sourceRecwindows = {0.0f, 0.0f, windows.width, windows.height};

    Texture2D pic = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecpic = {0.0f, 0.0f, pic.width, pic.height};

    Texture2D biere = LoadTexture("./image/piege/biere.png");
    Rectangle sourceRecBiere = {0.0f, 0.0f, biere.width, biere.height};

    Texture2D BallDemilitionTexture = LoadTexture("./image/piege/BallDemolition.png");
    Rectangle sourceBallDemilition = {0.0f, 0.0f, BallDemilitionTexture.width, BallDemilitionTexture.height};

    //Game boutons 
    Texture2D Bouton_PausePoly = LoadTexture("image/mapPolytech/Bouton_pause_polytech.png");
    Texture2D Bouton_Music = LoadTexture("image/mapPolytech/Bouton_music_polytech.png");
    Texture2D Bouton_Menu = LoadTexture("image/mapPolytech/Bouton_menu_polytech.png");

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)Bouton_Menu.height;
    Rectangle MenusourceRec = { 0, 0, (float)Bouton_Menu.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)Bouton_Music.height;
    Rectangle MsourceRec = { 0, 0, (float)Bouton_Music.width, MframeHeight };

    // Define frame rectangle for drawing pauseHorror button
    float PframeHeight = (float)Bouton_PausePoly.height;
    Rectangle PsourceRec = { 0, 0, (float)Bouton_PausePoly.width, PframeHeight };

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { screenWidth/2.0f, screenHeight/1.58f, Perso.width, Perso.height };
    Rectangle destRecPlayerUP = { screenWidth/2.0f, screenHeight/1.2f, Perso.width, Perso.height };
    Rectangle destRecPlayerDown = { screenWidth/2.0f, screenHeight/2.2f, Perso.width, Perso.height };

    Rectangle MbtnBounds = { screenWidth - Bouton_Music.width, screenHeight - Bouton_Music.height, (float)Bouton_Music.width, MframeHeight }; // Music Button
    Rectangle MenubtnBounds = { Bouton_Menu.width, screenHeight - Bouton_Menu.height, (float)Bouton_Menu.width, MenuframeHeight }; // Menu Button
    Rectangle PbtnBounds = { 0.0f, screenHeight - Bouton_PausePoly.height, (float)Bouton_PausePoly.width, PframeHeight }; // pauseHorror Game Button

    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int PbtnState = 0;               // pauseHorror Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // pauseHorror Button action should be activated

    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

    // initialisation des personnages 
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

    struct Piege envPieges[] = {
        {Poursuivant, false, false, {400,504,100,100},{400,504,100,100}, 4, {400,0}, russian, 74, {600,504}, origine, {420,504,70,65}, sourceRecRussian, NULL },
        {Poursuivant, false, false, {1100,504,100,100},{1100,504,100,100}, 4, {400,0}, windows, 75, {800,504}, origine, {1100,504,60,55}, sourceRecwindows, NULL },
        {Poursuivant, false, false, {3200,504,100,100},{3200,504,100,100}, 4, {350,0}, russian, 76, {400,504}, origine, {3200,504,70,65}, sourceRecRussian, NULL },
        {Pique, false, false, {4590,490,50,34},{4590,490,50,34}, 2, {0,0}, pic, 77, {0,0}, origine, {4590,490,50,34}, sourceRecpic, NULL },
        {Pique, false, false, {4790,490,50,34},{4790,490,50,34}, 2, {0,0}, pic, 78, {0,0}, origine, {4790,490,50,34}, sourceRecpic, NULL },
        {LiquideTueur, false, false,{4950,-100,200,300},{4950,-100,200,300}, 2, {ParticulePositionHaut, WATER}, biere, 79, {0,0}, origine, {5000,170,100,200},sourceRecBiere, NULL },
        {Poursuivant, false, false, {7300,560,190,190},{7300,560,190,190}, 4, {250,0}, windows, 80, {800,504}, origine, {7320,560,150,100}, sourceRecwindows, NULL },
        {Poursuivant, false, false, {8500,504,100,100},{8500,504,100,100}, 4, {20,0}, russian, 81, {50,504}, origine, {8500,504,70,65}, sourceRecRussian, NULL },
        {BallDemolition, false, false, {2850,-242,85,85},{2850,-242,85,85}, 4, {2.0f,0}, BallDemilitionTexture, 82, {500.0f, 0.0f}, {2350,-242}, {2855,-237,75,75}, sourceBallDemilition, NULL }
    };

    int envPiegesLength = sizeof(envPieges)/sizeof(envPieges[0]);


    //positionnement des colisions pour le back ground 
    EnvItem envItems[] = {
        //mur du début 
        {{ -382, 0, 10, 10000 }, 1, BLANK},

        // Sol
        {{-500, 504, 2500, 150 }, 1, GOLD}, 
        //zone de mortPolytech sur tous le jeu
        {{ -1500, 650, 14000, 10 }, 2, BLANK},

        {{ -200, 400, 200, 20 }, 1, GRAY}, 
        {{ 100, 350, 200, 20 }, 1, GRAY},    
        {{ 400, 250, 150, 20 }, 1, GRAY},  
        {{ 700, 400, 100, 100 }, 1, BROWN},  //Buisson/Bac à fleurs solide

        //Zone de sauts 
        {{ 900, 320, 180, 10 }, 1, YELLOW}, 
        {{ 1190, 320, 80, 10 }, 1, YELLOW},
        {{ 1400, 280, 180, 10 }, 1, YELLOW},
        {{ 1700, 320, 180, 10 }, 1, YELLOW},

        {{ 2000, 380, 400, 20 }, 1, GRAY},


        //Fossé (Trou dans le sol)
        {{ 2500, 504, 300, 150 }, 1, GOLD}, 
        //Délimiteur GAUCHE du trou
        //Placé à la fin du sol précédent 
        {{ 2790, 400, 10, 104 }, 1, LIME},
        //Délimiteur DROIT du trou
        //Placé au début du sol suivant (x = 3200)
        {{ 3200, 400, 10, 104 }, 1, LIME},
        //sol
        {{ 3280, 400, 80, 10}, 1, GOLD},
    
        {{ 3200, 504, 1800, 150 }, 1, GOLD}, 

        // Parcours sur les toits
        {{ 2550, 250, 300, 20 }, 1, BLUE}, 
        {{ 3000, 180, 200, 20 }, 1, BLUE}, 
        {{ 3400, 250, 300, 20 }, 1, BLUE}, 

        {{ 3900, 300, 20, 200 }, 1, ORANGE}, 
        //plateform cachée pour pouvoir revenir en arrière 
        {{ 3920, 400, 50, 20 }, 1, BLANK}, 
        // Escalier pour monter au premier mur 
        {{ 3550, 450, 80, 20 }, 1, GRAY},   // Marche 1 
        {{ 3680, 380, 80, 20 }, 1, GRAY},   // Marche 2 
        {{ 3800, 320, 100, 20 }, 1, GRAY},  // Marche 3 
        {{ 3920, 504, 260, 1 }, 2, BLANK},
        
        {{ 4180, 200, 20, 300 }, 1, ORANGE},
        {{ 4250, 350, 60, 20 }, 1, GRAY},

        // Escalier de secours 
        {{ 4050, 180, 60, 15 }, 1, GRAY}, 
        
        //sol
        {{ 5000, 504, 3000, 150 }, 1, GOLD},

        // Petits obstacles (Bureaux/Chaises etc..)
        {{ 6000, 460, 40, 44 }, 2, RED},    
        {{ 6500, 460, 40, 44 }, 2, RED},    
        {{ 7000, 400, 40, 50 }, 2, RED},   
        {{ 6990, 100, 50, 10 }, 1, DARKGRAY},     

        //sol
        {{ 8000, 504, 2500, 150 }, 1, GOLD}, 

        {{ 4500, 450, 40, 60 }, 1, DARKGRAY},   
        {{ 4700, 350, 40, 160 }, 1, DARKGRAY}, 
        {{ 4900, 250, 40, 260 }, 1, DARKGRAY},
         
        //LABYRINTHE 
        //Structure Extérieure
        {{ 5100, 150, 750, 20 }, 1, DARKBLUE}, 
        {{ 5100, 500, 750, 20 }, 1, DARKBLUE}, 
        {{ 5100, 150, 20, 150 }, 1, DARKBLUE},  
        {{ 5850, 350, 20, 150 }, 1, DARKBLUE},


        {{ 5200, 380, 100, 20 }, 1, GRAY},      
        {{ 5350, 170, 20, 150 }, 1, DARKBLUE},  
        {{ 5350, 480, 90, 20 }, 2, RED},      

        {{ 5400, 420, 40, 10 }, 1, GRAY}, 
        {{ 5500, 320, 120, 20 }, 1, GRAY},      
        {{ 5550, 320, 20, 180 }, 1, DARKBLUE},

    
        {{ 5650, 170, 150, 50 }, 1, DARKBLUE}, 
        {{ 5700, 370, 60, 10 }, 2, RED},       
        {{ 5640, 420, 150, 10 }, 1, GRAY},

        
        {{ 5800, 300, 60, 20 }, 1, GRAY},       

        //"ZONE DE DANGER" 
        {{ 6000, 480, 200, 30 }, 2, RED}, 
        {{ 6000, 300, 100, 20 }, 1, GRAY},

        //sol
        {{ 10500, 504, 1070, 200 }, 1, GOLD}, 

        {{ 6300, 380, 120, 20 }, 1, GRAY}, 
        {{ 6500, 280, 120, 20 }, 1, GRAY}, 
        {{ 6700, 180, 150, 20 }, 1, DARKBLUE},
        
        {{ 7000, 504, 1000, 500 }, 0, BLANK},
        {{ 7200, 250, 80, 20 }, 1, YELLOW}, 
        {{ 7450, 320, 80, 20 }, 1, YELLOW},
        {{ 7700, 250, 80, 20 }, 1, YELLOW},

        
        {{ 8000, 450, 300, 20 }, 1, DARKGRAY},

        {{ 8100, 320, 100, 20 }, 1, DARKGRAY}, 
        {{ 8050, 180, 90, 20 }, 1, DARKGRAY},  
        {{ 8100, 90, 90, 20 }, 1, DARKGRAY},

        {{ 8400, 100, 40, 450 }, 1, DARKGRAY}, 
        {{ 8440, 300, 50, 10}, 1, RED},
        {{ 8400, 0, 40, 40 }, 1, DARKGRAY},   

        
        {{ 8600, 150, 50, 400 }, 1, GOLD},  
        {{ 8800, 350, 50, 200 }, 1, GOLD},     
        {{ 9000, 200, 50, 350 }, 1, GOLD},       

        //Mur de fin 
        {{ 9500, 0, 10, 1100 }, 1, DARKGRAY},

        //sol
        {{ 11000, 504, 600, 150 }, 1, GOLD},

     {envPieges[0].rectColition, envPieges[0].blocking, BLANK},
     {envPieges[1].rectColition, envPieges[1].blocking, BLANK},
     {envPieges[2].rectColition, envPieges[2].blocking, BLANK},
     {envPieges[3].rectColition, envPieges[3].blocking, BLANK},
     {envPieges[4].rectColition, envPieges[4].blocking, BLANK},
     {envPieges[5].rectColition, envPieges[5].blocking, BLANK},
     {envPieges[6].rectColition, envPieges[6].blocking, BLANK},
     {envPieges[7].rectColition, envPieges[7].blocking, BLANK},
     {envPieges[8].rectColition, envPieges[8].blocking, BLANK}

    };


    int envItemsLength = sizeof(envItems)/sizeof(envItems[0]);

    //init des liquide tueur
    for(int indice = 0; indice < envPiegesLength; indice++){
        if(envPieges[indice].idpiege == LiquideTueur){
            CircularBuffer *lb = (CircularBuffer*)malloc(sizeof(CircularBuffer));
            if (!lb) {
                printf("ERREUR allocation CircularBuffer\n");
                return -1;
            }
            int possition = envPieges[indice].speed.x; // je reutilse la speed dans Piege pour eviter de rajouter des atribue dans la struct
            int type = envPieges[indice].speed.y;	// pareille mais avec le type de particule
            Rectangle r = envPieges[indice].rectColition;
            //crée la zonne ou l'eau tombe et crée la colision a cette endroit
            if(!init_particule(type, r.x, r.y, r.width, r.height, lb, possition)){ // initialise les particule
                printf("ERREUR init_particule\n");
                free(lb);
                return -1;
            }
            envPieges[indice].liquideBuffer = lb; // buffer des particule
        }
    }

    //initialisation de la caméra
    Camera2D camera = { 0 };
    camera.target = player.position;
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    
    //création des valeurs pour l'affichage du background
    Rectangle sourceRecbackG = { 0.0f, 0.0f, backG.width, backG.height };
    Rectangle destRecbackG = {-1500, -260, backG.width, backG.height };
    Vector2 originback = { 50, 100};

    
    float zoomperso = 1.0f;
    Vector2 originPlayer = { (Perso.width*zoomperso)/2.0f, Perso.height*zoomperso };

    int countclick_poly = 0; //On va l'utiliser pour compter le nb de fois ou on a click sur le bouton music

    PlayMusicStream(map_Polytech_sound); //Starts playing the music

    SetTargetFPS(60);

    //game loop du main  
    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))) {
        UpdateMusicStream(map_Polytech_sound);

        //Mise à jour du rectangle par rapport à la position actuelle du joueur
        player.rectP = (Rectangle){ player.position.x - 17, player.position.y - 75, 35.0f, 75.0f };

        float deltaTime = GetFrameTime();

        mousePoint = GetMousePosition();
        
        MbtnAction = false;
        MenubtnAction = false;
        PbtnAction = false;
        
        UpdatePlayerPolytech(&player, envItems, envItemsLength, deltaTime);
        UpdatePoursuivant(player, &(envPieges[0]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[1]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[2]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
        UpdateLiquideTueur(player, &(envPieges[5]), envItems, IsKeyPressed(KEY_I),nbJoueur);
        UpdatePoursuivant(player, &(envPieges[6]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[7]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
        UpdateBallDemolition(player, &(envPieges[8]), envItems, IsKeyPressed(KEY_I), nbJoueur);

        if (IsKeyPressed(KEY_Z))
        {
            mortPolytech = false;
            pausePolytech = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ 150, 500 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pausePolytech = !pausePolytech;
            if(mortPolytech){
                mortPolytech = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pausePolytech){
                pausePolytech = ! pausePolytech;
                mortPolytech = false;
                findujeu = true;
                gotomenu = true;
            }
        }

        if(IsKeyPressed(KEY_P)){
            if (!mortPolytech){
                pausePolytech = !pausePolytech;
            }
        } 

        // Check Music button state
        if (CheckCollisionPointRec(mousePoint, MbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                MbtnState = 2;
                countclick_poly++;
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
            if(mortPolytech){
                mortPolytech = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
            pausePolytech = !pausePolytech;
            mortPolytech = false;
            findujeu = true;
            gotomenu = true;

        }

        if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
        {
            pausePolytech = !pausePolytech;
            if(mortPolytech){
                mortPolytech = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
        }

        if ((CheckCollisionPointRec(mousePoint, MbtnBounds))&&(MbtnState == 2))
        {
            if(countclick_poly % 2 != 0){
                StopMusicStream(map_Polytech_sound);
            }else{
                PlayMusicStream(map_Polytech_sound);
            }
        }


        //Appel camera
        UpdateCameraCenterPolytech(&camera, &player, envItems, envItemsLength, deltaTime, screenWidth, screenHeight);


        if (IsKeyPressed(KEY_P)){
            pausePolytech = !pausePolytech; // Bascule l'état (true devient false, false devient true)
        }
        BeginDrawing(); 
        
            ClearBackground(RAYWHITE);
            BeginMode2D(camera);

                Rectangle destInWorld = {
                    player.position.x,
                    player.position.y,
                    Perso.width * zoomperso,
                    Perso.height * zoomperso

                };

                //DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0.0f, WHITE);

                for (int i = 0; i < envItemsLength; i++){
                    DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }


                DrawRectangleRec(player.rectP, BLANK);
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0.0f, WHITE);
                DrawTexturePro(player.texture, sourceRecPlayer, destInWorld, originPlayer, 0, WHITE);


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


                if (victoirePolytech) {
                    // On dessine l'image un peu au dessus du joueur
                    DrawTexture(fireworks, 9300 - fireworks.width/2, 80, WHITE);
                }

            EndMode2D();
        


            if (IsKeyDown(KEY_W)) {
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
            
            if (IsKeyDown(KEY_D)) {
                sourceRecPlayer.width = -Perso.width;
            }
            else if (IsKeyDown(KEY_A)) {
                sourceRecPlayer.width = Perso.width;
            }

            //add music button
            DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
            if (MbtnState == 1)
            {
                DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, DARKBLUE); // Draw button frame
            }

            //add menu button
            DrawTextureRec(Bouton_Menu, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
           if (MenubtnState == 1)
            {
                DrawTextureRec(Bouton_Menu, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, DARKBLUE); // Draw button frame
            }
            
            //add pause button
            DrawTextureRec(Bouton_PausePoly, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
            if (PbtnState == 1)
            {
                DrawTextureRec(Bouton_PausePoly, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKBLUE); // Draw button frame
            }

            if (pausePolytech){// idee : quand mortPolytech l'ecran ne bouge plus sauf le perso qui saute et fini dans les meandre du neant
                if (player.speed>0 && !mortPolytech){
                    player.speed = 0;
                }
                
                // Rectangle semi-transparent pour estomper le jeu
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 100});


                // Texte "PAUSE"
                DrawText("PAUSE",
                screenWidth/2 - MeasureText("PAUSE", 60)/2,
                screenHeight/3.5 - 20,
                60, WHITE);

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
            
            
            if(mortPolytech){
                player.texture=PersoDeath;
            }
            else if (!player.canJump) {
            // Si le joueur ne peut PAS sauter, c'est qu'il est déjà en l'air
            // On affiche donc la texture de saut (Dragon_haut)
                player.texture = PersoUP;
            }
            else if (IsKeyDown(KEY_S)) {
                player.texture = PersoDOWN;
            }
            else if (IsKeyDown(KEY_E)) {
                player.texture = PersoTaunt;
            }
            else {
                player.texture=Perso;
            }

            //DrawTexturePro(player.texture, sourceRecPlayer, destRecPlayer, originPlayer, 0, WHITE);

            if (player.position.x >= 9200) {
                if (!victoirePolytech) { 
                    victoirePolytech = true;
                }
            }

            if (victoirePolytech){
                if (timerFin < 200) {
                    timerFin += 1;
                    // Texte "VICTOIRE"
                    DrawText("VICTOIRE",
                    GetScreenWidth()/2 - MeasureText("VICTOIRE", 60)/2,
                    GetScreenHeight()/3.5 - 20,
                    60, WHITE);
                }
                else {
                    findujeu = true ;
                    ending = true ;
                }
            }

        EndDrawing(); 

    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    if (findujeu && ending){
        findujeu = false;
        ending = true;
		for(int i = 0 ;i < envPiegesLength ; i++){
			if(envPieges[i].idpiege == LiquideTueur){
				free(envPieges[i].liquideBuffer->particles);
				free(envPieges[i].liquideBuffer);
			}
		}
        return 1;
    }
        
    if (findujeu && gotomenu){
        findujeu = false;
        ending = true;
		for(int i = 0 ;i < envPiegesLength ; i++){
			if(envPieges[i].idpiege == LiquideTueur){
				free(envPieges[i].liquideBuffer->particles);
				free(envPieges[i].liquideBuffer);
			}
		}
        return 2;
    }


    UnloadTexture(Perso);
    UnloadTexture(PersoUP);
    UnloadTexture(PersoDOWN);
    UnloadTexture(PersoDeath);
    UnloadTexture(PersoTaunt);
    UnloadTexture(Bouton_Menu);
    UnloadTexture(Bouton_Music);
    UnloadTexture(Bouton_PausePoly);
    UnloadTexture(backG);
    UnloadTexture(fireworks);
    UnloadMusicStream(map_Polytech_sound);

}


void UpdateCameraCenterPolytech(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height){
    camera->offset = (Vector2){ width/2.0f, height/2.0f };
    camera->target.x = player->position.x;
    camera->target.y = player->position.y-80;

}


void UpdatePlayerPolytech(Player *player, EnvItem *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_A) && player->canX_L && !pausePolytech && !victoirePolytech){
        player->position.x -= PLAYER_HOR_SPD*delta;
    } 

    if (IsKeyDown(KEY_D) && player->canX_R && !pausePolytech && !victoirePolytech){
        player->position.x += PLAYER_HOR_SPD*delta;
    } 

    if (IsKeyDown(KEY_SPACE) && player->canJump && !pausePolytech && !victoirePolytech){
        player->speed = -PLAYER_JUMP_SPD;
        player->canJump = false;
    }

    for (int i = 0; i < envItemsLength; i++){
        Vector2 *p = &(player->position);
        EnvItem *ei = envItems + i;

        if((ei->blocking == 2 || ei->blocking == 4) && (CheckCollisionRecs(ei->rect,player->rectP) ||(ei->blocking &&
            ei->rect.x <= p->x + 20 &&
            ei->rect.x + ei->rect.width >= p->x  - 20 &&
            ei->rect.y >= p->y &&
            ei->rect.y <= p->y + player->speed*delta))){

            mortPolytech = true;
            pausePolytech = true;
            break;
        }
    }

    //colisions vertical
    bool hitObstacleY = false;

    for (int i = 0; i < envItemsLength; i++){
    
        EnvItem *ei = envItems + i;
        Vector2 *p = &(player->position);

        if ((ei->blocking < 4) &&
            ei->rect.x <= p->x + 15 &&
            ei->rect.x + ei->rect.width >= p->x  - 15 &&
            ei->rect.y >= p->y &&
            ei->rect.y <= p->y + player->speed*delta)
        {
            hitObstacleY = true;
            player->speed = 0.0f;
            p->y = ei->rect.y;
            break;
        }
        if ((ei->blocking < 4) &&
            ei->rect.x <= p->x + 15 &&
            ei->rect.x + ei->rect.width >= p->x - 15 &&
            ei->rect.y + ei->rect.height <= p->y - 50 &&
            ei->rect.y + ei->rect.height >= p->y - 50 + player->speed*delta)
        {
            player->speed = 0.0f;
            p->y = ei->rect.y + ei->rect.height + 50;
            // On ne fait pas de break ici pour laisser la détection du sol prioritaire si besoin
        }

    }

    if (!hitObstacleY){
        player->position.y += player->speed*delta;
        player->speed += G*delta;
        player->canJump = false;
    }

    else player->canJump = true;


    // Collision horizontale DROITE
    bool hitObstacleX_R = false;
    for (int i = 0; i < envItemsLength; i++) {
        EnvItem *ei = &envItems[i];
        if (!(ei->blocking < 4)) continue;
        
        // Vérifie si le joueur est à la même hauteur que l'obstacle
        // On utilise -70 car le rectangle monte depuis les pieds
        if (player->position.y > ei->rect.y && 
            player->position.y - 50 < ei->rect.y + ei->rect.height) {
            
            // Si le pied droit (position.x + 25) touche le mur
            if (player->position.x + 15 > ei->rect.x && 
                player->position.x - 15 < ei->rect.x) {
                hitObstacleX_R = true;
                player->position.x = ei->rect.x - 15; // Recalage immédiat
                break;
            }
        }
    }
    player->canX_R = !hitObstacleX_R;

    // Collision horizontale GAUCHE
    bool hitObstacleX_L = false;
    for (int i = 0; i < envItemsLength; i++) {
        EnvItem *ei = &envItems[i];
        if (!(ei->blocking < 4)) continue;

        if (player->position.y > ei->rect.y && 
            player->position.y - 50 < ei->rect.y + ei->rect.height) {
            
            // Si le pied gauche (position.x - 25) touche le mur
            if (player->position.x - 15 < ei->rect.x + ei->rect.width && 
                player->position.x + 15 > ei->rect.x + ei->rect.width) {
                hitObstacleX_L = true;
                player->position.x = ei->rect.x + ei->rect.width + 15; // Recalage immédiat
                break;
            }
        }
    }
    player->canX_L = !hitObstacleX_L;

}
