#include "raylib.h"
#include "raymath.h"
#include "carte_horreur.h"
#include <stddef.h>


#define G 2000
#define PLAYER_JUMP_SPD 800.0f
#define PLAYER_HOR_SPD 300.0f
 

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

int carte_horreur(){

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
    Texture2D PersoUP = LoadTexture("image/map_horror/vampire_up.png");
    Texture2D PersoTaunt = LoadTexture("image/map_horror/vampire_taunt.png");

    Texture2D backG = LoadTexture("./image/map_horror/map_horreur_floor_clear.png"); // 1 cube de 32 pixel <=> 64 pixel

    Texture2D Victory = LoadTexture("./image/map_horror/Victory_image.png");
    
    Texture2D invisible = LoadTexture("image/piege/blank.png");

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
        //pour l'instant je met de coté les textures
    };

    //positionnement des colitions (se sont des rectangles)
    // On crée des obstacles répétitifs pour chaque étage devant les portes
    EnvItem envItems[60]; // Augmenté pour contenir les sols et les portes
    int idex = 0;
    //Mur gauche
    envItems[idex++] = (EnvItem){{ -50,0, 50, 5380 }, 1, BLACK };
    //Mur droit
    envItems[idex++] = (EnvItem){{ 1800,0, 50, 5380 }, 1, BLACK };
        
    //Sol de chaque étage
    for(int i = 0; i < 8; i++){
        envItems[idex++] = (EnvItem){{ 0, 615 + (i * FLOOR_HEIGHT), 1800, 20 }, 1, BLANK};
    }
    //Obstacles devant les 3 portes de chaque étage
    for(int i = 0; i < 8; i++) {
        float floorY = 615 + (i * FLOOR_HEIGHT);
        envItems[idex++] = (EnvItem){{ 330, floorY - 80, 225, 100 }, 1, RED}; // Porte 1
        envItems[idex++] = (EnvItem){{ 755, floorY - 80, 225, 100 }, 1, RED}; // Porte 2
        envItems[idex++] = (EnvItem){{ 1300, floorY - 80, 225, 100 }, 1, RED}; // Porte 3
    }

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

            //On verifie si le joueur a traverser l'etage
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

            //On vérifie si le joueur a gagné
            if (currentFloor == 7 && player.position.x > 1570){
                if ((finishFloor || currentFloor==reachedfloormax) && (IsKeyPressed(KEY_UP))){
                    victoryHorror = true;
                }
            }
            
        }

        camera.zoom += ((float)GetMouseWheelMove()*0.05f);

        if (camera.zoom > 3.0f) camera.zoom = 3.0f;
        else if (camera.zoom < 0.25f) camera.zoom = 0.25f;


        if (IsKeyPressed(KEY_Z))
        {
            mortHorror = false;
            pauseHorror = false;
            camera.zoom = 1.0f;
            player.position = (Vector2){ 180, 640 };
        }

        if(IsKeyPressed(KEY_P))
        {
            pauseHorror = ! pauseHorror;
            if(mortHorror){
                mortHorror = false;
                camera.zoom = 1.0f;
                player.position = (Vector2){ 180, 640 };
            }
        }

        if(IsKeyPressed(KEY_F)){  
            if(pauseHorror){
                pauseHorror = ! pauseHorror;
                mortHorror = false;
                findujeu = true;
                ending = true;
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

                //draw les collisions
                for (int i = 0; i < envItemsLength; i++) {
                    DrawRectangleRec(envItems[i].rect, envItems[i].color);
                }

                //draw les escaliers
                DrawRectangle(0, player.position.y - 80 , 200, 100, Fade(GREEN, 0.3f)); // Zone descente (Gauche)
                DrawRectangle(1570, player.position.y - 80, 200, 100, Fade(BLUE, 0.3f)); // Zone montée (Droite)

                //DrawCircleV(player.position, 5.0f, GOLD);
                

            EndMode2D();


            if(mortHorror){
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
    UnloadTexture(Bouton_pauseHorror);
    UnloadTexture(backG);
    UnloadTexture(Victory);
    UnloadTexture(invisible);
    UnloadMusicStream(map_Horror_sound);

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

