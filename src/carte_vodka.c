#include "raylib.h"
#include "raymath.h"
#include "carte_vodka.h"
#include <stddef.h>
#include <stdio.h>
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

bool mortCanard = false;
bool pause_Canard = false;
bool niveau_completerCanard = false;
//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void UpdatePlayerCanard(Player *player, EnvItem *envItems, int envItemsLength, float delta);
void UpdateCameraCenterCanard(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int carte_vodka(int nbJoueur){

    Vector2 origine = {0,0};
    mortCanard = false;
    pause_Canard = false;
    niveau_completerCanard = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    //InitWindow(screenWidth, screenHeight, "raylib [core] example - 2d camera platformer");

    int timermortCanard = 0;
    int timerFin = 0;

    
    Music map_vodka_sound = LoadMusicStream("./Sound/music_duck.mp3");   // Load map_vodka music
    //chargement des textures
    Texture2D Perso = LoadTexture("./image/carte_vodka/canard/canard_1.png");
    Texture2D PersoDeath = LoadTexture("./image/carte_vodka/canard/canard_4.png");
    Texture2D PersoAnge = LoadTexture("./image/carte_vodka/canard/canard_6.png");

    Texture2D PersoDOWN = LoadTexture("./image/carte_vodka/canard/canard_3.png");
    Texture2D PersoUP = LoadTexture("./image/carte_vodka/canard/canard_2.png");
    Texture2D PersoTaunt = LoadTexture("./image/carte_vodka/canard/canard_5.png");

    Texture2D canard_helico = LoadTexture("./image/carte_vodka/canard/canard_helico.png");
    Texture2D canard_helico_fin = LoadTexture("./image/carte_vodka/canard/canard_helico_fin.png"); // les 2 images on les même dimentions
    Rectangle sourceCanard_helico = {0.0f, 0.0f, canard_helico.width, canard_helico.height};

    Texture2D backG = LoadTexture("./image/carte_vodka/parallax_industrial_ani.png"); // 1 cube de 32 pixel <=> 64 pixel
    //Texture2D backG = LoadTexture("./image/parallax_industrial_ani_numeros texture.png"); // 1 cube de 32 pixel <=> 64 pixel


    Texture2D Bouton_Pause = LoadTexture("./image/carte_vodka/duck_pause.png");
    Texture2D Bouton_Music = LoadTexture("./image/carte_vodka/duck_music.png");
    Texture2D Bouton_Menu = LoadTexture("./image/carte_vodka/duck_menu.png");

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)Bouton_Menu.height;
    Rectangle MenusourceRec = { 0, 0, (float)Bouton_Menu.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)Bouton_Music.height;
    Rectangle MsourceRec = { 0, 0, (float)Bouton_Music.width, MframeHeight };

    // Define frame rectangle for drawing pause_Canard button
    float PframeHeight = (float)Bouton_Pause.height;
    Rectangle PsourceRec = { 0, 0, (float)Bouton_Pause.width, PframeHeight };


    Texture2D invisible = LoadTexture("./image/piege/blank.png");

    Texture2D russian = LoadTexture("./image/piege/russian.png");
    Rectangle sourceRecRussian = {0.0f, 0.0f, russian.width, russian.height};

    Texture2D russianStatic = LoadTexture("./image/piege/russianstatic.png");
    Rectangle sourceRecRussianStatic = {0.0f, 0.0f, russianStatic.width, russianStatic.height};

    Texture2D russianStaticBas = LoadTexture("./image/piege/russianstatic_bas.png");
    Rectangle sourceRecRussianStaticBas = {0.0f, 0.0f, russianStaticBas.width, russianStaticBas.height};

    Texture2D platformetombante1 = LoadTexture("./image/piege/platformetombante1.png");
    Rectangle sourceRecPlat1 = {0.0f, 0.0f, platformetombante1.width, platformetombante1.height};

    Texture2D platformetombante2 = LoadTexture("./image/piege/platformetombante2.png");
    Rectangle sourceRecPlat2 = {0.0f, 0.0f, platformetombante2.width, platformetombante2.height};

    Texture2D pique = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecPique = {0.0f, 0.0f, pique.width, pique.height};

    Texture2D pique2 = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecPique2 = {0.0f, 0.0f, 24, pique.height};

    Texture2D BallDemilitionTexture = LoadTexture("./image/piege/BallDemolition.png");
    Rectangle sourceBallDemilition = {0.0f, 0.0f, BallDemilitionTexture.width, BallDemilitionTexture.height};

	Texture2D tuyau = LoadTexture("./image/piege/tuyau.png");
    Rectangle sourceRecTuyau = {0.0f, 0.0f,tuyau.width, tuyau.height};

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { screenWidth/2.0f, screenHeight/1.58f, Perso.width, Perso.height };
    Rectangle destRecPlayerUP = { screenWidth/2.0f, screenHeight/1.332f, Perso.width, Perso.height };
    Rectangle destRecPlayerDown = { screenWidth/2.0f, screenHeight/2.15f, Perso.width, Perso.height };
    Vector2 originPlayer = { Perso.width/2, Perso.height };

    Rectangle MbtnBounds = { screenWidth - Bouton_Music.width, screenHeight - Bouton_Music.height, (float)Bouton_Music.width, MframeHeight }; // Music Button
    Rectangle MenubtnBounds = { Bouton_Menu.width, screenHeight - Bouton_Menu.height, (float)Bouton_Menu.width, MenuframeHeight }; // Menu Button
    Rectangle PbtnBounds = { 0.0f, screenHeight - Bouton_Pause.height, (float)Bouton_Pause.width, PframeHeight }; // Pause Game Button


    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int PbtnState = 0;               // Pause Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // Pause Button action should be activated

    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER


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
        //{idpiege, actif, termine, zoneAffichageOriginel, zoneAffichageActuelle, blocking, speed, texture, positionItem, cheminLineaire, positionIni, rectColition, sourcePiege}
    /* 0*/ {PlateformeTomb, false, false, {2784,276,512,64},{2784,276,512,64}, 3, {0,0}, platformetombante1, 40, {0,0}, origine, {2784,276,512,64}, sourceRecPlat1, NULL },
    /* 1*/ {Poursuivant, false, false, {632,334,100,100},{632,334,100,100}, 4, {250,0}, russian, 41, {100,526}, origine, {642,334,85,85}, sourceRecRussian, NULL },
    /* 2*/ {Poursuivant, false, false, {1920,334,100,100},{1920,334,100,100}, 4, {400,0}, russian, 42, {800,526}, origine, {1930,334,85,85}, sourceRecRussian, NULL },
    /* 3*/ {Pique, false, false, {3006,492,140,34},{3006,492,140,34}, 2, {0,0}, pique, 43, {0,0}, origine, {3006,492,140,34}, sourceRecPique2, NULL },
    /* 4*/ {Pique, false, false, {1534,108,24,34},{1534,108,24,34}, 2, {0,0}, pique2, 44, {0,0}, origine, {1534,108,24,34}, sourceRecPique2, NULL },
    /* 5*/ {Poursuivant, false, false, {4718,-306,100,100},{4718,-306,100,100}, 4, {1,0}, russian, 45, {1,-114}, origine, {4728,-306,85,85}, sourceRecRussian, NULL },
    /* 6*/ {Pique, false, false, {1534,108,24,34},{1534,108,24,34}, 2, {0,0}, pique2, 46, {0,0}, {0,0}, {1534,108,24,34}, sourceRecPique2, NULL },
    /* 7*/ {Poursuivant, false, true, {4448,206,100,100},{4448,206,100,100}, 4, {0,0}, russianStaticBas, 47, {0,206}, origine, {4473,206,55,85}, sourceRecRussianStaticBas, NULL },
    /* 8*/ {Pique, false, false, {4724,364,24,34},{4724,364,24,34}, 2, {0,0}, pique2, 48, {0,0}, origine, {4724,364,24,34}, sourceRecPique2, NULL },
    /* 9*/ {PlateformeTomb, false, false, {4704,334,128,128},{4704,334,128,128}, 3, {0,0}, platformetombante2, 49, {0,0}, origine, {4704,334,128,128}, sourceRecPlat2, NULL },
        // initialiser une BallDemolition n'est pas intuitif, il y a 2 point important dont l'un est calcular en fonction de l'autre ( zoneaffichage.x et .y 
        // sont calculer à partir de positionIni) pour un bonne initialisation il faut faire le premier calcul soit même (voir le update dans piege.c)
    /*10*/ {BallDemolition, false, false, {1808,-42,85,85},{1808,-42,85,85}, 4, {2.5f,0}, BallDemilitionTexture, 50, {350.0f, 0.0f}, {1500, 0}, {1813,-37,75,75}, sourceBallDemilition, NULL },
        // ce n'est pas un piege mais je vais utiliser ça pour faire la fin avec l'helico
    /*11*/ {HELICO, false, false, {6048,250,498,222},{6048,250,498,222}, 1, {0,0}, canard_helico, 51, {0,0}, origine, {6176,0,498,1000}, sourceCanard_helico, NULL },
        //ATTENTION à créer le envItem associer
    /*12*/ {LiquideTueur, false, false,{332,234,100,100},{332,234,100,100}, 2, {ParticulePositionHaut, WATER}, tuyau , 52, {0,0}, origine, {332,334,100,127},sourceRecTuyau, NULL },
    /*13*/ {LiquideTueur, false, false,{4256,-562,100,100},{4256,-562,100,100}, 2, {ParticulePositionHaut, WATER}, tuyau , 53, {0,0}, origine, {4256,-462,100,384},sourceRecTuyau, NULL }
    };

    int envPiegesLength = sizeof(envPieges)/sizeof(envPieges[0]);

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

    //positionnement des colitions (se sont des rectangles)
    // il faut que ce soit bien ordonnée c'est à dire :
    // d'abord toute les colitions normal
    // ensuit tout les piege DANS LE MÊME ORDRE que dans envPieges
    EnvItem envItems[] = {
        {{ -410, 526, 10000, 200 }, 1, BLANK },
        {{ 544, 270, 128, 128 }, 1, GRAY },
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
        {{ 4192, -242, 64 ,130 }, 1, BLACK},
        {{ 4384, -306, 64 ,194 }, 1, BLACK},
        {{ 4640, -242, 64 ,130 }, 1, BLACK},
        {{ 4832, -306, 64 ,194 }, 1, BLACK},
        {{ 5088, -242, 64 ,130 }, 1, BLACK},
        {{ 4384, 206, 128 ,260 }, 1, BLACK},
        {{ 4320, 270, 128 ,200 }, 1, BLACK},
        {{ 4256, 334, 128 ,140 }, 1, BLACK},
        {{ 4192, 398, 128 ,70 }, 1, BLACK},
        {{ 4832, 206, 128 ,260 }, 1, BLACK},
        {{ 4768, 270, 128 ,200 }, 1, BLACK},
        {{ 4640, 398, 130 ,70 }, 1, BLACK},
        {{ 5216, 206, 128 ,260 }, 1, BLACK},
        {{ 5152, 270, 128 ,200 }, 1, BLACK},
        {{ 5088, 334, 128 ,140 }, 1, BLACK},
        {{ 5024, 398, 128 ,70 }, 1, BLACK},
        {{ 4000, 334, 128 ,65 }, 1, BLACK},
        {{ 3936, 398, 70 ,1 }, 1, BLACK},
        {envPieges[0].rectColition, envPieges[0].blocking, GRAY},
        {envPieges[1].rectColition, envPieges[1].blocking, GRAY},
        {envPieges[2].rectColition, envPieges[2].blocking, GRAY},
        {envPieges[3].rectColition, envPieges[3].blocking, GRAY},
        {envPieges[4].rectColition, envPieges[4].blocking, GRAY},
        {envPieges[5].rectColition, envPieges[5].blocking, GRAY},
        {envPieges[6].rectColition, envPieges[6].blocking, GRAY},
        {envPieges[7].rectColition, envPieges[7].blocking, GRAY},
        {envPieges[8].rectColition, envPieges[8].blocking, GRAY},
        {envPieges[9].rectColition, envPieges[9].blocking, GRAY},
        {envPieges[10].rectColition, envPieges[10].blocking, GRAY},
        {envPieges[11].rectColition, envPieges[11].blocking, GRAY},
 		{envPieges[12].rectColition, envPieges[12].blocking, GRAY},
 		{envPieges[13].rectColition, envPieges[13].blocking, GRAY}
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

    int countclick_duck = 0; //On va l'utiliser pour compter le nb de fois ou on a click sur le bouton music

    PlayMusicStream(map_vodka_sound); //Starts playing the music

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))){
        // Update
        //----------------------------------------------------------------------------------

        UpdateMusicStream(map_vodka_sound);

        // Mise à jour du rectangle rouge par rapport à la position actuelle du joueur
        player.rectP = (Rectangle){ player.position.x - 21, player.position.y - 65, 45.0f, 65.0f };


        float deltaTime = GetFrameTime();

        mousePoint = GetMousePosition();
        
        MbtnAction = false;
        MenubtnAction = false;
        PbtnAction = false;


        UpdatePlayerCanard(&player, envItems, envItemsLength, deltaTime);
        UpdatePlatformeMobile(player, &(envPieges[0]), envItems, G, deltaTime, IsKeyPressed(KEY_U), nbJoueur);
        UpdatePlatformeMobile(player, &(envPieges[9]), envItems, G, deltaTime, IsKeyPressed(KEY_U), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[1]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[2]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[5]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdatePoursuivant(player, &(envPieges[7]), envItems, G, deltaTime, IsKeyPressed(KEY_Y), nbJoueur);
        UpdateBallDemolition(player, &(envPieges[10]), envItems, IsKeyPressed(KEY_I), nbJoueur);
		UpdateLiquideTueur(player, &(envPieges[12]), envItems, IsKeyPressed(KEY_G),nbJoueur);
        UpdateLiquideTueur(player, &(envPieges[13]), envItems, IsKeyPressed(KEY_G),nbJoueur);
        if (IsKeyPressed(KEY_Z))
        {
            mortCanard = false;
            pause_Canard = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ 150, 500 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pause_Canard = !pause_Canard;
            if(mortCanard){
                mortCanard = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pause_Canard){
                pause_Canard = ! pause_Canard;
                mortCanard = false;
                findujeu = true;
                ending = true;
            }
        }

        // Check Music button state
        if (CheckCollisionPointRec(mousePoint, MbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                MbtnState = 2;
                countclick_duck++;
            }
            else MbtnState = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
        }
            else MbtnState = 0;
               
        // Check Menu button state
        if (CheckCollisionPointRec(mousePoint, MenubtnBounds))
        {
            //usleep(250000);
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MenubtnState = 2;
            else MenubtnState = 1;
            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MenubtnAction = true;
        }
        else MenubtnState = 0;

        // Check Pause button state
        if (CheckCollisionPointRec(mousePoint, PbtnBounds))
        {
            //usleep(250000);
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
            //usleep(250000);
            //pause_Canard = ! pause_Canard;
            if(mortCanard){
                
                mortCanard = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
            pause_Canard = ! pause_Canard;
            mortCanard = false;
            findujeu = true;
            gotomenu = true;

        }

        if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2) && !pause_Canard)
        {
            //usleep(250000);
            pause_Canard = ! pause_Canard;
            if(mortCanard){
                mortCanard = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
        }

        if ((CheckCollisionPointRec(mousePoint, MbtnBounds))&&(MbtnState == 2))
        {
            if(countclick_duck % 2 != 0){
                StopMusicStream(map_vodka_sound);
            }else{
                PlayMusicStream(map_vodka_sound);
            }
        }


        // Call camera
        UpdateCameraCenterCanard(&camera, &player, envItems, envItemsLength, deltaTime, screenWidth, screenHeight);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(LIGHTGRAY);

            BeginMode2D(camera);
                //DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);
                
                //draw tout les colitioins
                for (int i = 0; i < envItemsLength; i++) {
                        DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                DrawRectangleRec(player.rectP, RED);
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);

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
            EndMode2D();

            if(mortCanard){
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
            else if (!niveau_completerCanard){
                player.texture = Perso;
            }
            else {
                player.texture = invisible;
            }

            if (IsKeyDown(KEY_D) && !mortCanard) {
                sourceRecPlayer.width = -Perso.width;
            }
            else if (IsKeyDown(KEY_A) && !mortCanard) {
                sourceRecPlayer.width = Perso.width;
            }

            DrawTexturePro(player.texture, sourceRecPlayer, player.cameraPlayerACT, originPlayer, 0, WHITE);
            
            if (mortCanard){
                DrawTexturePro(PersoAnge, sourceRecPlayer, player.cameraPlayerActAnge, originPlayer, 0, WHITE);
            }
            else {
                timermortCanard = 0;
            }

            if (pause_Canard){// idee : quand mortCanard l'ecran ne bouge plus sauf le perso qui saute et fini dans les meandre du neant
                if (player.speed>0 && !mortCanard){
                    player.speed = 0;
                }
                else if (timermortCanard < 3) {
                    timermortCanard += 1;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timermortCanard < 6) {
                    timermortCanard += 1;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 4;
                }
                else if (timermortCanard < 9) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 6;
                }
                else if (timermortCanard < 12) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y -= 8;
                    player.cameraPlayerACT.x -= 8;
                }
                else if (timermortCanard < 15) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 6;
                }
                else if (timermortCanard < 18) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 4;
                }
                else if (timermortCanard < 21) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 10;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timermortCanard < 24) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 12;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timermortCanard < 27) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 15;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timermortCanard < 45) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
                    player.cameraPlayerACT.y += 19;
                    player.cameraPlayerACT.x -= 2;
                }
                else if (timermortCanard < 300) {
                    timermortCanard += 1;
                    player.cameraPlayerActAnge.y -= 3;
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

            if(mortCanard){
                player.texture=PersoDeath;
            }
            else {
                player.texture=Perso;
            }

            //add music button
            DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
            if (MbtnState == 1)
            {
                DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, DARKGRAY); // Draw button frame
            }

            //add menu button
            DrawTextureRec(Bouton_Menu, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
            if (MenubtnState == 1)
            {
                DrawTextureRec(Bouton_Menu, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, DARKGRAY); // Draw button frame
            }
            
            //add pause_Canard button
            DrawTextureRec(Bouton_Pause, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
            if (PbtnState == 1 && !pause_Canard)
            {
                DrawTextureRec(Bouton_Pause, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKGRAY); // Draw button frame
            }

            // ici c'est la fin de jeu qui se fait
            if (CheckCollisionRecs(player.rectP, envPieges[11].rectColition)){
                niveau_completerCanard = true;
                envPieges[11].texture = canard_helico_fin;
            }

            if (niveau_completerCanard){
                // Texte "VICTOIRE"
                    DrawText("VICTOIRE",
                    GetScreenWidth()/2 - MeasureText("VICTOIRE", 60)/2,
                    GetScreenHeight()/3.5 - 20,
                    60, WHITE);
                if (timerFin < 75) {
                    timerFin += 1;
                }
                else if (timerFin < 90) {
                    timerFin += 1;
                    envPieges[11].zoneAffichageActuelle.y -= 1;
                }
                else if (timerFin < 175) {
                    timerFin += 1;
                    envPieges[11].zoneAffichageActuelle.y -= 2;
                }
                else if (timerFin < 300) {
                    timerFin += 1;
                    envPieges[11].zoneAffichageActuelle.y -= 3;
                    envPieges[11].zoneAffichageActuelle.x -= 10;
                }
                else {
                    findujeu = true ;
                    gotomenu = true ;
                }
            }
        EndDrawing();
        //----------------------------------------------------------------------------------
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
        UnloadTexture(Perso);
        UnloadTexture(PersoUP);
        UnloadTexture(PersoDOWN);
        UnloadTexture(PersoDeath);
        UnloadTexture(PersoTaunt);
        UnloadTexture(Bouton_Menu);
        UnloadTexture(Bouton_Music);
        UnloadTexture(Bouton_Pause);
        UnloadMusicStream(map_vodka_sound);   //Unload music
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
        UnloadTexture(Perso);
        UnloadTexture(PersoUP);
        UnloadTexture(PersoDOWN);
        UnloadTexture(PersoDeath);
        UnloadTexture(PersoTaunt);
        UnloadTexture(Bouton_Menu);
        UnloadTexture(Bouton_Music);
        UnloadTexture(Bouton_Pause);
        UnloadMusicStream(map_vodka_sound); //Unload music
        return 2;
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    


    //CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    
    return 0;
}

void UpdatePlayerCanard(Player *player, EnvItem *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_A) && player->canX_L && !pause_Canard && !niveau_completerCanard) player->position.x -= PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_D) && player->canX_R && !pause_Canard && !niveau_completerCanard) player->position.x += PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_SPACE) && player->canJump && !pause_Canard && !niveau_completerCanard)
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

            mortCanard = true;
            pause_Canard = true;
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

void UpdateCameraCenterCanard(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height)
{
    if (IsKeyDown(KEY_W) && IsKeyDown(KEY_Q) && !mortCanard) {
        player->cameraPlayerACT = player->cameraPlayerUP;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-150;
    }
    else if (IsKeyDown(KEY_S) && IsKeyDown(KEY_Q) && !mortCanard) {
        player->cameraPlayerACT = player->cameraPlayerDOWN;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y+20;
    }
    else if (!mortCanard){
        player->cameraPlayerACT = player->cameraPlayer;
        player->cameraPlayerActAnge = player->cameraPlayer;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-80;
    }
}
