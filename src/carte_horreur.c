#include "raylib.h"
#include "raymath.h"
#include "carte_horreur.h"
#include <stddef.h>


#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f
 

//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
//void UpdatePlayer(Player *player, EnvItem *envItems, int envItemsLength, float delta);
//void UpdateCameraCenter(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);void UpdateCameraCenterInsideMap(Camera2D *camera, Player *player, EnvItem *envItems, int envItemsLength, float delta, int width, int height);
//void UpdateEnvItems(EnvItem item[], struct Piege p[], int decalage, int tailleItems);;
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int carte_horreur(){

    bool mort = false;
    bool pause = false;

    bool findujeu = false;
    bool gotomenu = false;
    bool ending = false;

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    //chargement des textures:

    Texture2D Perso = LoadTexture("../image/map_horror/vampire_perso.png");
    Texture2D PersoDeath = LoadTexture("../image/map_horror/vampire_dead.png");

    Texture2D PersoDOWN = LoadTexture("../image/map_horror/vampire_down.png");
    Texture2D PersoUP = LoadTexture("../image/map_horror/vampire_up.png");
    Texture2D PersoTaunt = LoadTexture("../image/map_horror/vampire_taunt.png");

    Texture2D backG = LoadTexture("../image/map_horror/map_horreur_floor.png"); // 1 cube de 32 pixel <=> 64 pixel
    
    Texture2D invisible = LoadTexture("../image/piege/blank.png");

    Texture2D Bouton_Pause = LoadTexture("../image/carte_vodka/duck_pause.png");
    Texture2D Bouton_Music = LoadTexture("../image/carte_vodka/duck_music.png");
    Texture2D Bouton_Menu = LoadTexture("../image/carte_vodka/duck_menu.png");

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)Bouton_Menu.height;
    Rectangle MenusourceRec = { 0, 0, (float)Bouton_Menu.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)Bouton_Music.height;
    Rectangle MsourceRec = { 0, 0, (float)Bouton_Music.width, MframeHeight };

    // Define frame rectangle for drawing pause button
    float PframeHeight = (float)Bouton_Pause.height;
    Rectangle PsourceRec = { 0, 0, (float)Bouton_Pause.width, PframeHeight };

    //création des valeurs pour l'affichage du jouer
    Rectangle sourceRecPlayer = { 0.0f, 0.0f, -Perso.width, Perso.height };
    Rectangle destRecPlayer = { screenWidth/2.0f, screenHeight/1.58f, Perso.width, Perso.height };
    Rectangle destRecPlayerUP = { screenWidth/2.0f, screenHeight/1.332f, Perso.width, Perso.height };
    Rectangle destRecPlayerDown = { screenWidth/2.0f, screenHeight/2.15f, Perso.width, Perso.height };

    Rectangle MbtnBounds = { screenWidth - Bouton_Music.width, screenHeight - Bouton_Music.height, (float)Bouton_Music.width, MframeHeight }; // Music Button
    Rectangle MenubtnBounds = { Bouton_Menu.width, screenHeight - Bouton_Menu.height, (float)Bouton_Menu.width, MenuframeHeight }; // Menu Button
    Rectangle PbtnBounds = { 0.0f, screenHeight - Bouton_Pause.height, (float)Bouton_Pause.width, PframeHeight }; // Pause Game Button

    
    Vector2 originPlayer = { Perso.width/2, Perso.height };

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

    //les valeur des pièges sont initialisé
    struct Piege envPieges[] = {
        //{idpiege, actif, zoneAffichageOriginel, zoneAffichageActuelle, blocking, vitesse, atexture, texture}
        {1, false, false, {352,334,640,64}, 3, 0, false, invisible, 21 }
        //pour l'instant je met de coté les textures
    };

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
        {{ 3744, 462, 10000 ,80 }, 1, GRAY},
        {envPieges[0].zoneAffichageOriginel, envPieges[0].blocking, GRAY}
    };
    int envItemsLength = sizeof(envItems)/sizeof(envItems[0]);

    //initialisation de la caméra
    Camera2D camera = { 0 };
    camera.target = player.position;
    camera.offset = (Vector2){ screenWidth/2.0f, screenHeight/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    
    //création des valeurs pour l'affichage du background
    float scale = 1.1f;
    Rectangle sourceRecbackG = { 1.0f, 1.0f, backG.width, backG.height };
    Rectangle destRecbackG = { -360.0f,0.0f, backG.width*scale, backG.height*scale};
    
    Vector2 originback = {0.0f, 0.0f};

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (((!findujeu)&&(!ending))||((!findujeu)&&(!gotomenu))){
        // Update
        //----------------------------------------------------------------------------------



        // Mise à jour du rectangle rouge par rapport à la position actuelle du joueur
        player.rectP = (Rectangle){ player.position.x - 21, player.position.y - 65, 45.0f, 65.0f };


        float deltaTime = GetFrameTime();

        mousePoint = GetMousePosition();
        
        MbtnAction = false;
        MenubtnAction = false;
        PbtnAction = false;

        UpdatePlayer(&player, envItems, envItemsLength, deltaTime);
        UpdatePlatformeMobile(&(envPieges[0]), envItems, G, deltaTime, IsKeyPressed(KEY_T));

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
                ending = true;
            }
        }

        // Check Music button state
        if (CheckCollisionPointRec(mousePoint, MbtnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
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

        // Check Pause button state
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
            //pause = ! pause;
            if(mort){
                mort = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
            }
            pause = ! pause;
            mort = false;
            findujeu = true;
            gotomenu = true;

        }

        if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
        {
            pause = ! pause;
            if(mort){
                mort = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 150, 500 };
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
                    if (envItems[i].blocking <= 2) {
                        DrawRectangleRec(envItems[i].rect, envItems[i].color);
                    }
                }

                DrawRectangleRec(player.rectP, RED);
                
                DrawTexturePro(backG, sourceRecbackG, destRecbackG, originback, 0, WHITE);

                //draw tout les elements mobiles
                for (int i = 0; i < envItemsLength; i++) {
                    if (envItems[i].blocking >= 3) {
                        DrawRectangleRec(envItems[i].rect, envItems[i].color);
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

            if (IsKeyDown(KEY_D)) {
                sourceRecPlayer.width = -Perso.width;
            }
            else if (IsKeyDown(KEY_A)) {
                sourceRecPlayer.width = Perso.width;
            }

            DrawTexturePro(player.texture, sourceRecPlayer, player.cameraPlayerACT, originPlayer, 0, WHITE);
            
            if (pause)
            {
                if (player.speed>0){player.speed = 0;}
                // Rectangle semi-transparent pour estomper le jeu
                DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 150});

                // Texte "PAUSE"
                DrawText("PAUSE",
                screenWidth/2 - MeasureText("PAUSE", 40)/2,
                screenHeight/2 - 20,
                40, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur P pour reprendre",
                screenWidth/2 - MeasureText("Appuyez sur P pour reprendre", 20)/2,
                screenHeight/2 + 20,
                20, WHITE);

                // Instructions pour reprendre
                DrawText("Appuyez sur F pour fin",
                screenWidth/2 - MeasureText("Appuyez sur F pour fin", 20)/2,
                screenHeight/1.5 + 20,
                20, WHITE);


            }


            if(mort){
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
            
            //add pause button
            DrawTextureRec(Bouton_Pause, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
            if (PbtnState == 1)
            {
                DrawTextureRec(Bouton_Pause, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKGRAY); // Draw button frame
            }

            //DrawTexturePro(player.texture, sourceRecPlayer, destRecPlayer, originPlayer, 0, WHITE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    if (findujeu && ending){
            return 1;
        }
        
    if (findujeu && gotomenu){
            return 2;
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    findujeu = false;
    ending = true;
    UnloadTexture(Perso);
    UnloadTexture(PersoUP);
    UnloadTexture(PersoDOWN);
    UnloadTexture(PersoDeath);
    UnloadTexture(PersoTaunt);
    UnloadTexture(Bouton_Menu);
    UnloadTexture(Bouton_Music);
    UnloadTexture(Bouton_Pause);

    //CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------
    
    return 0;
}

