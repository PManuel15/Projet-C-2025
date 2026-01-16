#include "raylib.h"
#include "raymath.h"
#include "carte_horreur.h"
#include "liquidetueurs.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


#define G 1800
#define PLAYER_JUMP_SPD 1000.0f
#define PLAYER_HOR_SPD 300.0f
 
//#define HELICO 0
//#define PlateformeTomb 1
#define Poursuivant 2
#define Pique 3
#define BallDemolition 4
#define LiquideTueur 5

#define FLOOR_HEIGHT 680
#define STAIRS_WIDTH 200
 
bool mortHorror = false;
bool pauseHorror = false;
bool niveau_completerHorror = false;

//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void UpdatePlayerHorror(Player *player, EnvItem *envItems, int envItemsLength, float delta);
void UpdateCameraCenterHorror(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

//Floor floors[NUM_FLOORS];

int carte_horreur(int nbJoueur){

    Vector2 origine = {0,0};

    mortHorror = false;
    pauseHorror = false;
    niveau_completerHorror = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;

    int currentFloor = 0; //to start from the RDC

    bool finishFloor = false;
    int reachedfloormax = 0;

    bool victoryHorror = false;

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;


    Music map_Horror_sound = LoadMusicStream("./Sound/creepy_song.mp3");   // Load map_Horror music

    //chargement des textures:
    Texture2D Perso = LoadTexture("image/map_horror/vampire_perso.png");
    Texture2D PersoDeath = LoadTexture("image/map_horror/vampire_dead.png");

    Texture2D PersoDOWN = LoadTexture("image/map_horror/vampire_down.png");
    Texture2D PersoUP = LoadTexture("image/map_horror/Vampire_up.png");
    Texture2D PersoTaunt = LoadTexture("image/map_horror/vampire_taunt.png");

    Texture2D backG = LoadTexture("./image/map_horror/map_horreur_floor_clear.png"); // 1 cube de 32 pixel <=> 64 pixel

    Texture2D Victory = LoadTexture("./image/map_horror/Victory_image.png");
    
    Texture2D invisible = LoadTexture("image/piege/blank.png");

    Texture2D boss_snake = LoadTexture("./image/map_horror/piege_horror/serpent.png");
    Rectangle sourceRecSnake = {0.0f, 0.0f, boss_snake.width, boss_snake.height};

    Texture2D boss_clown = LoadTexture("./image/map_horror/piege_horror/boss_clown.png");
    Rectangle sourceRecClown = {0.0f, 0.0f, boss_clown.width, boss_clown.height};

    Texture2D final_boss = LoadTexture("./image/map_horror/piege_horror/boss1.png");
    Rectangle sourceRecBoss = {0.0f, 0.0f, final_boss.width, final_boss.height};

    Texture2D boss_chucky = LoadTexture("./image/map_horror/piege_horror/chucky.png");
    Rectangle sourceRecChucky = {0.0f, 0.0f, boss_chucky.width, boss_chucky.height};

    Texture2D hache = LoadTexture("./image/map_horror/piege_horror/hache.png");
    Rectangle sourceRecHache = {0.0f, 0.0f, hache.width, hache.height};

    Texture2D tuyau = LoadTexture("./image/map_horror/piege_horror/tuyau_horror.png");
    Rectangle sourceRecTuyau = {0.0f, 0.0f,tuyau.width, tuyau.height};

    Texture2D pique = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecPique = {0.0f, 0.0f, pique.width, pique.height};

    Texture2D pique2 = LoadTexture("./image/piege/spikes.png");
    Rectangle sourceRecPique2 = {0.0f, 0.0f, 24, pique.height};

    Texture2D etage = LoadTexture("./image/map_horror/etage.png");
    float EtageframeHeight = (float)etage.height;
    Rectangle sourceRecEtage = {0.0f, 0.0f, etage.width, etage.height};


    Texture2D Bouton_pauseHorror = LoadTexture("image/map_horror/bouton_horror_pause.png");
    Texture2D Bouton_Music = LoadTexture("image/map_horror/bouton_horror_music.png");
    Texture2D Bouton_Menu = LoadTexture("image/map_horror/bouton_horror_menu.png");

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)Bouton_Menu.height;
    Rectangle MenusourceRec = { 0, 0, (float)Bouton_Menu.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)Bouton_Music.height;
    Rectangle MsourceRec = { 0, 0, (float)Bouton_Music.width, MframeHeight };

    // Define frame rectangle for drawing pauseHorror button
    float PframeHeight = (float)Bouton_pauseHorror.height;
    Rectangle PsourceRec = { 0, 0, (float)Bouton_pauseHorror.width, PframeHeight };

    // Define frame rectangle for drawing victory image
    float VframeHeight = (float)Victory.height;
    Rectangle VsourceRec = { 0, 0, (float)Victory.width, VframeHeight };

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { screenWidth/2.0f, screenHeight/1.58f, Perso.width, Perso.height };
    Rectangle destRecPlayerUP = { screenWidth/2.0f, screenHeight/1.332f, Perso.width, Perso.height };
    Rectangle destRecPlayerDown = { screenWidth/2.0f, screenHeight/2.15f, Perso.width, Perso.height };

    Rectangle MbtnBounds = { screenWidth - Bouton_Music.width, screenHeight - Bouton_Music.height, (float)Bouton_Music.width, MframeHeight }; // Music Button
    Rectangle MenubtnBounds = { Bouton_Menu.width, screenHeight - Bouton_Menu.height, (float)Bouton_Menu.width, MenuframeHeight }; // Menu Button
    Rectangle PbtnBounds = { 0.0f, screenHeight - Bouton_pauseHorror.height, (float)Bouton_pauseHorror.width, PframeHeight }; // pauseHorror Game Button

    Rectangle VbtnBounds = { 0.0f, 0.0f, (float)Victory.width, VframeHeight }; // Victory Image

    Rectangle Etage1P1btnBounds = {330,(615 + (6 * FLOOR_HEIGHT))- 250, (float)etage.width, EtageframeHeight }; //Porte 1 Etage 1
    Rectangle Etage1P2btnBounds = {755,(615 + (6 * FLOOR_HEIGHT))- 250, (float)etage.width, EtageframeHeight }; //Porte 2 Etage 1
    Rectangle Etage1P3btnBounds = {1300,(615 + (6 * FLOOR_HEIGHT))- 250, (float)etage.width, EtageframeHeight }; //Porte 3 Etage 1
    Rectangle Etage3P2btnBounds = {755, 615 + (4 * FLOOR_HEIGHT) - 250, (float)etage.width, EtageframeHeight }; //Porte 2 Etage 3
    Rectangle Etage7P1btnBounds = {330, 615 - 250, (float)etage.width, EtageframeHeight }; //Porte 1 Etage 7
    Rectangle Etage7P2btnBounds = {330, 615 - 200, (float)etage.width, EtageframeHeight }; //Porte 2 Etage 7
    Rectangle Etage7P3btnBounds = {1300, 615  - 250, (float)etage.width, EtageframeHeight }; //Porte 3 Etage 7

    
    Vector2 originPlayer = { Perso.width/2, Perso.height };

    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int PbtnState = 0;               // pauseHorror Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // pauseHorror Button action should be activated

    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

    //création des valeurs pour l'affichage des pièges
    //Rectangle rectpiegeN1 = {288,334,64,64}

    //les valeur du personnage sont initialisé
    Player player = { 0 };
    player.position = (Vector2){ 180, 5340 };
    player.texture = Perso;
    player.speed = 0;
    player.canJump = false;
    player.canX_L = true;
    player.canX_R = true;
    player.cameraPlayerACT = destRecPlayer;
    player.cameraPlayer = destRecPlayer;
    player.cameraPlayerUP = destRecPlayerUP;
    player.cameraPlayerDOWN = destRecPlayerDown;
    

    //les valeur des pièges sont initialisé
    struct Piege envPieges[] = {
        //{idpiege, actif, termine, zoneAffichageOriginel, zoneAffichageActuelle, blocking, speed, texture, positionItem, cheminLineaire, positionIni, rectColition, sourcePiege}
    /* 0*/ {Pique, false, false, {755,(615 + (7 * FLOOR_HEIGHT))-80,200,34},{755,(615 + (7 * FLOOR_HEIGHT))-80,200,34}, 2, {0,0}, pique, 17, {0,0}, origine, {755,(615 + (7 * FLOOR_HEIGHT))-80,200,34}, sourceRecPique, NULL },
    /* 1*/ {Pique, false, false, {330,(615 + (7 * FLOOR_HEIGHT))-80,200,34},{330,(615 + (7 * FLOOR_HEIGHT))-80,200,34}, 2, {0,0}, pique, 18, {0,0}, origine, {330,(615 + (7 * FLOOR_HEIGHT))-80,200,34}, sourceRecPique, NULL },
    
    /* 2*/ {Poursuivant, false, false, {555, 4695, 100, 100},{555, 4695, 100, 100}, 4, {250,1}, boss_snake, 19, {100,4695}, origine, {565, 4705, 80, 80}, sourceRecSnake, NULL },
    /* 3*/ {Poursuivant, false, false, {330+225,(615 + (4 * FLOOR_HEIGHT)),100,100},{330+225,(615 + (4 * FLOOR_HEIGHT)),100,100}, 4, {400,1}, boss_clown, 20, {800, (615 + (4 * FLOOR_HEIGHT))}, origine, {330+225,(615 + (4 * FLOOR_HEIGHT)),100,100}, sourceRecClown, NULL },
    
    /* 4*/ {Pique, false, false, {1300,(615 + (5 * FLOOR_HEIGHT))-50,200,34},{1300,(615 + (5 * FLOOR_HEIGHT))-50,200,34}, 2, {0,0}, pique, 21, {0,0}, origine, {1300,(615 + (5 * FLOOR_HEIGHT))-50,200,34}, sourceRecPique, NULL },
    /* 5*/ {Pique, false, false, {350,(615 + (3 * FLOOR_HEIGHT))-50,200,34},{350,(615 + (3 * FLOOR_HEIGHT))-50,200,34}, 2, {0,0}, pique2, 22, {0,0}, origine, {350,(615 + (3 * FLOOR_HEIGHT))-50,150,34}, sourceRecPique2, NULL },
    /* 6*/ {Pique, false, false, {1350,(615 + (3 * FLOOR_HEIGHT)-50),200,34},{1350,(615 + (3 * FLOOR_HEIGHT))-50,200,34}, 2, {0,0}, pique2, 23, {0,0}, origine, {1350,(615 + (3 * FLOOR_HEIGHT))-50,150,34}, sourceRecPique2, NULL },
    
    /* 7*/ {Poursuivant, false, false, {330+225,(615 + (2 * FLOOR_HEIGHT)),100,100},{330+225,(615 + (2 * FLOOR_HEIGHT)),100,100}, 4, {0,0}, boss_chucky, 24, {100,(615 + (2 * FLOOR_HEIGHT))}, origine, {330+225,(615 + (2 * FLOOR_HEIGHT)),100,100}, sourceRecChucky, NULL },
    /* 8*/ {Poursuivant, false, false, {700,615,347,300},{700,615,347,300}, 4, {200,0}, final_boss, 25, {100,615}, origine, {700,615,347,300}, sourceRecBoss, NULL },
    
        // initialiser une BallDemolition n'est pas intuitif, il y a 2 point important dont l'un est calcular en fonction de l'autre ( zoneaffichage.x et .y 
        // sont calculer à partir de positionIni) pour un bonne initialisation il faut faire le premier calcul soit même (voir le update dans piege.c)
    /*9*/ {BallDemolition, false, false, {755,(615 + (0 * FLOOR_HEIGHT)),171,300},{755,(615 + (0 * FLOOR_HEIGHT)),171,300}, 4, {2.5f,0}, hache, 26, {350.0f, 0.0f}, {755 + 50, (615 + (0 * FLOOR_HEIGHT))}, {755,(615 + (0 * FLOOR_HEIGHT)),171,300}, sourceRecHache, NULL },
    
        //ATTENTION à créer le envItem associer
    /*10*/ {LiquideTueur, false, false,{330+225,(615 + (5 * FLOOR_HEIGHT))-500,300,218},{330+225,(615 + (5 * FLOOR_HEIGHT))-500,300,218}, 2, {ParticulePositionHaut, WATER}, tuyau , 27, {0,0}, origine, {330+225,(615 + (5 * FLOOR_HEIGHT))-282,300,218},sourceRecTuyau, NULL }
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
    // On crée des obstacles répétitifs pour chaque étage devant les portes
    EnvItem envItems[100]; // Augmenté pour contenir les sols et les portes
    int idex = 0;
    //Mur gauche
    envItems[idex++] = (EnvItem){{ -50,0, 50, 5380 }, 1, BLACK };
    //Mur droit
    envItems[idex++] = (EnvItem){{ 1800,0, 50, 5380 }, 1, BLACK };
        
    //Sol de chaque étage
    for(int i = 0; i < 8; i++){
        envItems[idex++] = (EnvItem){{ 0, 615 + (i * FLOOR_HEIGHT), 1800, 20 }, 1, BLANK};
    }
    
    //Plateforme devant les 3 portes de chaque étage
    
    /*for(int i = 0; i < 8; i++) {
        float floorY = 615 + (i * FLOOR_HEIGHT);
        envItems[idex++] = (EnvItem){{ 330, floorY - 280, 200, 47 }, 1, BLANK}; // Porte 1
        envItems[idex++] = (EnvItem){{ 755, floorY - 280, 200, 47 }, 1, BLANK}; // Porte 2
        envItems[idex++] = (EnvItem){{ 1300, floorY - 280, 200, 47 }, 1, BLANK}; // Porte 3
    }*/

    envItems[idex++] = (EnvItem){{ 330, 615 + (6 * FLOOR_HEIGHT) - 250, 200, 47 }, 1, BLANK}; // Porte 1 Etage 1
    envItems[idex++] = (EnvItem){{ 755, 615 + (6 * FLOOR_HEIGHT)-250, 200, 47 }, 1, BLANK}; // Porte 2 Etage 1
    envItems[idex++] = (EnvItem){{ 1300, 615 + (6 * FLOOR_HEIGHT)-250, 200, 47 }, 1, BLANK}; // Porte 3 Etage 1

    envItems[idex++] = (EnvItem){{ 755, 615 + (4 * FLOOR_HEIGHT) - 250, 200, 47 }, 1, BLANK}; // Porte 2 Etage 3
    
    envItems[idex++] = (EnvItem){{ 330, 615 , 200, 47 }, 1, BLANK}; // Porte 1 Etage 7
    envItems[idex++] = (EnvItem){{ 755, 615 - 250, 200, 47 }, 1, BLANK}; // Porte 2 Etage 7
    envItems[idex++] = (EnvItem){{ 1300, 615 , 200, 47 }, 1, BLANK}; // Porte 3 Etage 7

    envItems[idex++] = (EnvItem){envPieges[0].rectColition, envPieges[0].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[1].rectColition, envPieges[1].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[2].rectColition, envPieges[2].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[3].rectColition, envPieges[3].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[4].rectColition, envPieges[4].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[5].rectColition, envPieges[5].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[6].rectColition, envPieges[6].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[7].rectColition, envPieges[7].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[8].rectColition, envPieges[8].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[9].rectColition, envPieges[9].blocking, GRAY};
    envItems[idex++] = (EnvItem){envPieges[10].rectColition, envPieges[10].blocking, GRAY};



    //envItems[0]=(EnvItem){{ -410, 526, 10000, 200 }, 1, BLANK };
    int envItemsLength = idex;

    //initialisation de la caméra
    Camera2D camera = { 0 };
    camera.target = player.position;
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    //création des valeurs pour l'affichage du background
    float scale = 1.0f;
    Rectangle sourceRecbackG = { 0.0f, 0.0f, backG.width, backG.height };
    Rectangle destRecbackG = { 0.0f,0.0f, backG.width*scale, backG.height*scale};
    
    Vector2 originback = {0.0f, 0.0f};

    int countclick_horror = 0; //On va l'utiliser pour compter le nb de fois ou on a click sur le bouton music

    PlayMusicStream(map_Horror_sound); //Starts playing the music

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))){
        // Update
        //----------------------------------------------------------------------------------

        UpdateMusicStream(map_Horror_sound);

        // Mise à jour du rectangle rouge par rapport à la position actuelle du joueur
        player.rectP = (Rectangle){ player.position.x - 25, player.position.y - 70, 50, 70 };


        float deltaTime = GetFrameTime();

        mousePoint = GetMousePosition();
        
        MbtnAction = false;
        MenubtnAction = false;
        PbtnAction = false;

        if (!pauseHorror && !mortHorror){
            UpdatePlayerHorror(&player, envItems, envItemsLength, deltaTime);
            
            UpdatePoursuivant(player, &(envPieges[2]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
            UpdatePoursuivant(player, &(envPieges[3]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
            UpdatePoursuivant(player, &(envPieges[7]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
            UpdatePoursuivant(player, &(envPieges[8]), envItems, G, deltaTime, IsKeyPressed(KEY_I), nbJoueur);
            
            UpdateBallDemolition(player, &(envPieges[9]), envItems, IsKeyPressed(KEY_I), nbJoueur);
		    UpdateLiquideTueur(player, &(envPieges[10]), envItems, IsKeyPressed(KEY_I), nbJoueur);



        
            //Pour changer d'étages
            // Escaliers de gauche pour monter (KEY_UP)
            if (player.position.x > 1570 && currentFloor < 7) {
                if ((finishFloor || currentFloor<reachedfloormax) && (IsKeyPressed(KEY_UP))){
                    currentFloor++;
                    if (finishFloor){
                        reachedfloormax++;}
                    player.position.y -= FLOOR_HEIGHT;
                    finishFloor = false;
        
                }
            }
            // Escaliers de droite pour descendre (KEY_DOWN)
            if (player.position.x < 200 && currentFloor >= 0) {
                finishFloor = (currentFloor==reachedfloormax);
                if (currentFloor>0 && (IsKeyPressed(KEY_DOWN))){
                    currentFloor--;
                    player.position.y += FLOOR_HEIGHT;
                }
            }

            // Vérification victoire after floor 7
            if (currentFloor == 8 && player.position.x > 1570){
                if ((finishFloor || currentFloor==reachedfloormax) && (IsKeyPressed(KEY_UP))){
                    victoryHorror = true;
                }
            }

            if (victoryHorror){
                findujeu = true;
                ending = true;
            }
            
            
        }

        if (IsKeyPressed(KEY_Z))
        {
            mortHorror = false;
            pauseHorror = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ 180, 5340 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pauseHorror = ! pauseHorror;
            if(mortHorror){
                mortHorror = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 180, 5340 };
                currentFloor = 0;
                reachedfloormax = 0; 
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pauseHorror){
                pauseHorror = ! pauseHorror;
                mortHorror = false;
                findujeu = true;
                gotomenu = true;
            }
        }


        // Check Music button state
        if (CheckCollisionPointRec(mousePoint, MbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                MbtnState = 2;
                countclick_horror++;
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
            //pauseHorror = ! pauseHorror;
            if(mortHorror){
                mortHorror = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 180, 5340 };
                currentFloor = 7;
            }
            pauseHorror = ! pauseHorror;
            mortHorror = false;
            findujeu = true;
            gotomenu = true;

        }

        if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
        {
            pauseHorror = ! pauseHorror;
            if(mortHorror){
                mortHorror = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 180, 5340 };
                currentFloor = 7;
            }
        }

        if ((CheckCollisionPointRec(mousePoint, MbtnBounds))&&(MbtnState == 2))
        {
            if(countclick_horror % 2 != 0){
                StopMusicStream(map_Horror_sound);
            }else{
                PlayMusicStream(map_Horror_sound);
            }
        }

        // Call camera
        UpdateCameraCenterHorror(&camera, &player, envItems, envItemsLength, deltaTime, screenWidth, screenHeight);
        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(BLACK);

            BeginMode2D(camera);

                //DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, BLANK);
                
                //draw les collisions
                for (int i = 0; i < envItemsLength; i++) {
                    DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                DrawRectangleRec(player.rectP, BLANK);
                
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);

                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage1P1btnBounds.x, Etage1P1btnBounds.y }, WHITE); //Etage 1 Porte 1
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage1P2btnBounds.x, Etage1P2btnBounds.y }, WHITE); //Etage 1 Porte 1
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage1P3btnBounds.x, Etage1P3btnBounds.y }, WHITE); //Etage 1 Porte 1
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage3P2btnBounds.x, Etage3P2btnBounds.y }, WHITE); //Etage 3 Porte 2
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage7P1btnBounds.x, Etage7P1btnBounds.y }, WHITE); //Etage 7 Porte 1
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage7P2btnBounds.x, Etage7P2btnBounds.y }, WHITE); //Etage 7 Porte 2
                DrawTextureRec(etage, sourceRecEtage, (Vector2){ Etage7P3btnBounds.x, Etage7P3btnBounds.y }, WHITE); //Etage 7 Porte 3
                

                /*//draw les escaliers
                DrawRectangle(0, player.position.y - 80 , 200, 100, Fade(GREEN, 0.3f)); // Zone descente (Gauche)
                DrawRectangle(1570, player.position.y - 80, 200, 100, Fade(BLUE, 0.3f)); // Zone montée (Droite)*/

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

                //test
                /*for (int i = 0; i < envPiegesLength; i++) {
                    // On dessine le rectangle ACTUEL (celui qui bouge avec la physique)
                    DrawRectangleLinesEx(envPieges[i].zoneAffichageActuelle, 2, RED); 
    
                    // Optionnel : dessiner aussi le rectangle de collision dans envItems pour vérifier la synchro
                    DrawRectangleLinesEx(envItems[envPieges[i].positionItem].rect, 2, GREEN);
                }*/
                

            EndMode2D();


            if(mortHorror){
                player.texture=PersoDeath;
            }
            else if (IsKeyDown(KEY_W) || IsKeyDown(KEY_SPACE)) {
                player.texture = PersoUP;
            }
            else if (IsKeyDown(KEY_S)) {
                player.texture = PersoDOWN;
            }
            else if (IsKeyDown(KEY_E)) {
                player.texture = PersoTaunt;

            }else if (!niveau_completerHorror){
                player.texture = Perso;
            }
            else {
                player.texture = invisible;
            }

            if (IsKeyDown(KEY_D) && !mortHorror) {
                sourceRecPlayer.width = -Perso.width;
            }
            else if (IsKeyDown(KEY_A) && !mortHorror) {
                sourceRecPlayer.width = Perso.width;
            }

            DrawTexturePro(player.texture, sourceRecPlayer, player.cameraPlayerACT, originPlayer, 0, WHITE);
            

            if (pauseHorror)
            {
                if (player.speed>0){player.speed = 0;}
                // Rectangle semi-transparent pour estomper le jeu
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 150});

                // Texte "pauseHorror"
                DrawText("pauseHorror",
                screenWidth/2 - MeasureText("pauseHorror", 40)/2,
                screenHeight/2 - 20,
                40, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur P pour reprendre",
                screenWidth/2 - MeasureText("Appuyez sur P pour reprendre", 20)/2,
                screenHeight/2 + 20,
                20, WHITE);

                // Instructions pour finir
                DrawText("Appuyez sur F pour fin",
                screenWidth/2 - MeasureText("Appuyez sur F pour fin", 20)/2,
                screenHeight/1.5 + 20,
                20, WHITE);


            }

            if(mortHorror){
                player.texture=PersoDeath;
            }
            else {
                player.texture=Perso;
            }

            if(victoryHorror){
                DrawTextureRec(Victory, VsourceRec, (Vector2){ VbtnBounds.x, VbtnBounds.y }, WHITE);
            }


            //add music button
            DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
            if (MbtnState == 1)
            {
                DrawTextureRec(Bouton_Music, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, DARKPURPLE); // Draw button frame
            }

            //add menu button
            DrawTextureRec(Bouton_Menu, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
           if (MenubtnState == 1)
            {
                DrawTextureRec(Bouton_Menu, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, DARKPURPLE); // Draw button frame
            }
            
            //add pauseHorror button
            DrawTextureRec(Bouton_pauseHorror, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
            if (PbtnState == 1)
            {
                DrawTextureRec(Bouton_pauseHorror, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKPURPLE); // Draw button frame
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    if (findujeu && ending){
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
        UnloadTexture(Bouton_pauseHorror);
        UnloadTexture(backG);
        UnloadTexture(Victory);
        UnloadTexture(invisible);
        UnloadMusicStream(map_Horror_sound);
        return 1;
    }
        
    if (findujeu && gotomenu){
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
        UnloadTexture(Bouton_pauseHorror);
        UnloadTexture(backG);
        UnloadTexture(Victory);
        UnloadTexture(invisible);
        UnloadMusicStream(map_Horror_sound);
        return 2;
    }



    // De-Initialization
    //--------------------------------------------------------------------------------------
    findujeu = false;
    ending = true;
    victoryHorror = false;
    

    //CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    
    return 0;
}

void UpdatePlayerHorror(Player *player, EnvItem *envItems, int envItemsLength, float delta)
{
    if (IsKeyDown(KEY_A) && player->canX_L && !pauseHorror && !niveau_completerHorror) player->position.x -= PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_D) && player->canX_R && !pauseHorror && !niveau_completerHorror) player->position.x += PLAYER_HOR_SPD*delta;
    if (IsKeyDown(KEY_SPACE) && player->canJump && !pauseHorror && !niveau_completerHorror)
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

            mortHorror = true;
            pauseHorror = true;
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

void UpdateCameraCenterHorror(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height)
{
    if (IsKeyDown(KEY_W) && IsKeyDown(KEY_Q) && !mortHorror) {
        player->cameraPlayerACT = player->cameraPlayerUP;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-150;
    }
    else if (IsKeyDown(KEY_S) && IsKeyDown(KEY_Q) && !mortHorror) {
        player->cameraPlayerACT = player->cameraPlayerDOWN;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y+20;
    }
    else if (!mortHorror){
        player->cameraPlayerACT = player->cameraPlayer;
        player->cameraPlayerActAnge = player->cameraPlayer;
        camera->offset = (Vector2){ width/2.0f, height/2.0f };
        camera->target.x = player->position.x;
        camera->target.y = player->position.y-80;
    }
}

