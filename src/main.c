#include "raylib.h"
#include "carte_vodka.h"
#include <unistd.h>

//------------------------------------------------------------------------------------------
// Types and Structures Definition
//------------------------------------------------------------------------------------------
typedef enum GameScreen { LOGO = 0, REGLES, TITLE, PLAYER, MAP_CHOICE, STORY, COUNTDOWN, GAMEPLAY, ENDING } GameScreen;

typedef enum NbPlayer { ONE = 1, TWO = 2 } NbPlayer;

typedef enum MAP {Duck, SquidGame, Psych, Polytech, NONE} MAP;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Our Game Menu");
    InitAudioDevice();

    //----------------IMAGES/TEXTURES/SOUNDS-------------------------------------------------------

    //Sound fx_start_Button = LoadSound("resources/buttonfx.wav");   // Load button sound
    Texture2D Background = LoadTexture("../image/menu_images/Background.png"); // Load Background texture
    Texture2D start_button = LoadTexture("../image/menu_images/startButton1.png"); // Load Start button texture
    Texture2D exit_button = LoadTexture("../image/menu_images/exit_button.png"); // Load Exit button texture
    Texture2D menu_button = LoadTexture("../image/menu_images/menu_button.png"); // Load Menu button texture
    Texture2D music_button = LoadTexture("../image/menu_images/music_button.png"); // Load music button texture
    Texture2D exitGame_button = LoadTexture("../image/menu_images/exit_game.png"); // Load Exit from Game button texture
    Texture2D Oneplayer_button = LoadTexture("../image/menu_images/player1_button.png"); // Load 1 player button texture
    Texture2D Twoplayers_button = LoadTexture("../image/menu_images/2player_button.png"); // Load 2 players button texture
    Texture2D ImageEnding = LoadTexture("../image/menu_images/image_ending.png"); // Load Ending image texture
    Texture2D replay_button = LoadTexture("../image/menu_images/replay_button.png"); // Load replay button texture
    Texture2D countdown_image = LoadTexture("../image/menu_images/countdown_image.png"); // Load countdown image texture

    Texture2D MAP_DUCK = LoadTexture("../image/menu_images/MAP_duck.png"); // Load the image of our first map (duck thief) texture
    Texture2D MAP_SQUIDGAME = LoadTexture("../image/menu_images/MAP_Squid.png"); // Load the image of our second map (Squid Game) texture
    Texture2D MAP_PSYCH = LoadTexture("../image/menu_images/MAP_Story3.png"); // Load the image of our 3rd map (Horror Mental Hospital) texture
    Texture2D MAP_POLYTECH = LoadTexture("../image/menu_images/MAP_polytech.png"); // Load the image of our 4th map (Polytech) texture

    Texture2D STORY_DUCK = LoadTexture("../image/menu_images/STORY_DUCKVODKA.png"); // Load the image of our first map STORY(duck thief) texture
    Texture2D STORY_SQUIDGAME = LoadTexture("../image/menu_images/STORY_SQUIDGAME.png"); // Load the image of our second map STORY(Squid Game) texture
    Texture2D STORY_HORROR = LoadTexture("../image/menu_images/STORY_HORROR.png"); // Load the image of our 3rd map STORY (Horror Mental Hospital) texture
    Texture2D STORY_POLYTECH = LoadTexture("../image/menu_images/STORY_POLYTECH.png"); // Load the image of our 4th map STORY(Polytech) texture

    // Define frame rectangle for drawing start button
    float SframeHeight = (float)start_button.height;
    Rectangle SsourceRec = { 0, 0, (float)start_button.width, SframeHeight };

    // Define frame rectangle for drawing exit button
    float EframeHeight = (float)exit_button.height;
    Rectangle EsourceRec = { 0, 0, (float)exit_button.width, EframeHeight };

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)menu_button.height;
    Rectangle MenusourceRec = { 0, 0, (float)menu_button.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)music_button.height;
    Rectangle MsourceRec = { 0, 0, (float)music_button.width, MframeHeight };

    // Define frame rectangle for drawing exit from game button
    float EGframeHeight = (float)exitGame_button.height;
    Rectangle EGsourceRec = { 0, 0, (float)exitGame_button.width, EGframeHeight };

    // Define frame rectangle for drawing 1 player button
    float OnePframeHeight = (float)Oneplayer_button.height;
    Rectangle OnePsourceRec = { 0, 0, (float)Oneplayer_button.width, OnePframeHeight };

    // Define frame rectangle for drawing 1 player button
    float TwoPframeHeight = (float)Twoplayers_button.height;
    Rectangle TwoPsourceRec = { 0, 0, (float)Twoplayers_button.width, TwoPframeHeight };

    // Define frame rectangle for drawing the ending image
    float EndingframeHeight = (float)ImageEnding.height;
    Rectangle EndingsourceRec = { 0, 0, (float)ImageEnding.width, EndingframeHeight };

    // Define frame rectangle for drawing replay button
    float RframeHeight = (float)replay_button.height;
    Rectangle RsourceRec = { 0, 0, (float)replay_button.width, RframeHeight };

    // Define frame rectangle for drawing background
    float BframeHeight = (float)Background.height;
    Rectangle BsourceRec = { 0, 0, (float)Background.width, BframeHeight };

    // Define frame rectangle for drawing countown image
    float CframeHeight = (float)countdown_image.height;
    Rectangle CsourceRec = { 0, 0, (float)countdown_image.width, CframeHeight };

    /********************************** MAPS **************************************/

    // Define frame rectangle for drawing MAP_DUCK image
    float DframeHeight = (float)MAP_DUCK.height;
    Rectangle DsourceRec = { 0, 0, (float)MAP_DUCK.width, DframeHeight };

    // Define frame rectangle for drawing MAP_SQUIDGAME image
    float SGframeHeight = (float)MAP_SQUIDGAME.height;
    Rectangle SGsourceRec = { 0, 0, (float)MAP_SQUIDGAME.width, SGframeHeight };

    // Define frame rectangle for drawing MAP_PSYCH image
    float PframeHeight = (float)MAP_PSYCH.height;
    Rectangle PsourceRec = { 0, 0, (float)MAP_PSYCH.width, PframeHeight };

    // Define frame rectangle for drawing MAP_POLYTECH image
    float PopoframeHeight = (float)MAP_POLYTECH.height;
    Rectangle PoposourceRec = { 0, 0, (float)MAP_POLYTECH.width, PopoframeHeight };

    /********************************** MAPS STORY **************************************/

    // Define frame rectangle for drawing MAP_DUCK image
    float SDframeHeight = (float)STORY_DUCK.height;
    Rectangle SDsourceRec = { 0, 0, (float)STORY_DUCK.width, SDframeHeight };

    // Define frame rectangle for drawing MAP_SQUIDGAME image
    float SSGframeHeight = (float)STORY_SQUIDGAME.height;
    Rectangle SSGsourceRec = { 0, 0, (float)STORY_SQUIDGAME.width, SSGframeHeight };

    // Define frame rectangle for drawing MAP_PSYCH image
    float SPframeHeight = (float)STORY_HORROR.height;
    Rectangle SPsourceRec = { 0, 0, (float)STORY_HORROR.width, SPframeHeight };

    // Define frame rectangle for drawing MAP_POLYTECH image
    float SPopoframeHeight = (float)STORY_POLYTECH.height;
    Rectangle SPoposourceRec = { 0, 0, (float)STORY_POLYTECH.width, SPopoframeHeight };





    // Define button bounds on screen
    Rectangle SbtnBounds = { screenWidth/2.0f - start_button.width/2.0f, screenHeight/2.0f - start_button.height/2.0f, (float)start_button.width, SframeHeight }; //Start Button
    Rectangle EbtnBounds = { screenWidth/2.0f - exit_button.width/2.0f, (screenHeight/2.0f - start_button.height/2.0f) + SframeHeight + 20.0f, (float)exit_button.width, EframeHeight };//Exit Button
    Rectangle MbtnBounds = { screenWidth - music_button.width, screenHeight - music_button.height, (float)music_button.width, MframeHeight }; // Music Button
    Rectangle OnePbtnBounds = { screenWidth/4.0f - Oneplayer_button.width/4.0f, screenHeight/2.0f - Oneplayer_button.height/2.0f, (float)Oneplayer_button.width, OnePframeHeight }; // 1 Player Button
    Rectangle TwoPbtnBounds = { screenWidth/1.2f - Twoplayers_button.width/1.2f, screenHeight/2.0f - Twoplayers_button.height/2.0f, (float)Twoplayers_button.width, TwoPframeHeight }; // 2 Players Button
    Rectangle EGbtnBounds = { 0.0f, screenHeight - exitGame_button.height, (float)exitGame_button.width, EGframeHeight }; // Exit Game Button
    Rectangle MenubtnBounds = { exitGame_button.width, screenHeight - menu_button.height, (float)menu_button.width, MenuframeHeight }; // Menu Button
    Rectangle RbtnBounds = { replay_button.width, screenHeight - replay_button.height, (float)replay_button.width, RframeHeight }; // Replay Button
    Rectangle DbtnBounds = { 150, 100, (float)MAP_DUCK.width, DframeHeight }; // MAP_DUCK button
    Rectangle SGbtnBounds = { 450 , 100, (float)MAP_SQUIDGAME.width, SGframeHeight }; // MAP_SQUIDGAME button
    Rectangle PbtnBounds = { 150 , 300, (float)MAP_PSYCH.width, PframeHeight }; // MAP_PSYCH button
    Rectangle PopobtnBounds = { 450 , 300, (float)MAP_POLYTECH.width, PopoframeHeight }; // MAP_POLYTECH button


    //Define the images bounds on screen
    Rectangle EndingbtnBounds = { 0.0f, 0.0f, (float)ImageEnding.width, EndingframeHeight }; // Ending Image
    Rectangle BbtnBounds = { 0.0f, 0.0f, (float)Background.width, BframeHeight }; // Background Image
    Rectangle CbtnBounds = { 0.0f, 0.0f, (float)countdown_image.width, CframeHeight }; // Countdown Image

    Rectangle SDbtnBounds = { 0.0f, 0.0f, (float)STORY_DUCK.width, SDframeHeight }; // Duck Vodka Image
    Rectangle SSGbtnBounds = { 0.0f, 0.0f, (float)STORY_SQUIDGAME.width, SSGframeHeight }; // Squid Game Image
    Rectangle SPbtnBounds = { 0.0f, 0.0f, (float)STORY_HORROR.width, SPframeHeight }; // Horror Mental Hospital Image
    Rectangle SPopobtnBounds = { 0.0f, 0.0f, (float)STORY_POLYTECH.width, SPopoframeHeight }; // Polytech Image
    

    
    int SbtnState = 0;               // Start Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool SbtnAction = false;         // Start Button action should be activated
    int EbtnState = 0;               // Exit Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool EbtnAction = false;         // Exit Button action should be activated
    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int OnePbtnState = 0;               // 1 player Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool OnePbtnAction = false;         // 1 player Button action should be activated
    int TwoPbtnState = 0;               // 2 players Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool TwoPbtnAction = false;         // 2 players Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int EGbtnState = 0;               // Exit Game Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool EGbtnAction = false;         // Exit Game Button action should be activated
    int RbtnState = 0;               // Replay Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool RbtnAction = false;         // Replay Button action should be activated
    int DbtnState = 0;               // MAP_DUCK Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool DbtnAction = false;         // MAP_DUCK Button action should be activated
    int SGbtnState = 0;               // MAP_SQUIDGAME Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool SGbtnAction = false;         // MAP_SQUIDGAME Button action should be activated
    int PbtnState = 0;               // MAP_PSYCH Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // MAP_PSYCH Button action should be activated
    int PopobtnState = 0;               // MAP_POLYTECH Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PopobtnAction = false;         // MAP_POLYTECH Button action should be activated


    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

    GameScreen currentScreen = LOGO; 

    NbPlayer numberplayer;

    MAP map_choice;
    
    int framesCounter = 0;          // Useful to count frames
    int framesCounterCuntdown = 0;  // Useful to count frames for our countdown

    SetTargetFPS(60);               // Set desired framerate (frames-per-second)
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        
        mousePoint = GetMousePosition();
        
        SbtnAction = false;
        EbtnAction = false;
        MbtnAction = false;
        OnePbtnAction = false;
        TwoPbtnAction = false;
        MenubtnAction = false;
        EGbtnAction = false;
        RbtnAction = false; 
        DbtnAction = false;
        SGbtnAction = false;
        PbtnAction = false;
        PopobtnAction = false;


        switch (currentScreen)
        {
            case LOGO:
            {

                framesCounter++;    // Count frames

                // Wait for 2 seconds (120 frames) before jumping to REGLES screen
                if (framesCounter > 120)
                {
                    currentScreen = REGLES;
                }
            } break;

            case REGLES:
            {
                // Check Music button state
                if (CheckCollisionPointRec(mousePoint, MbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
                    else MbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
                }
                else MbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;

                // Press enter to change to TITLE screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    usleep(450000);
                    currentScreen = TITLE;
                }
            } break;
            
            case TITLE:
            {
                framesCounter++;
                // Check Start button state
                if (CheckCollisionPointRec(mousePoint, SbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) SbtnState = 2;
                    else SbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) SbtnAction = true;
                }
                else SbtnState = 0;

                // Check Exit button state
                if (CheckCollisionPointRec(mousePoint, EbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EbtnState = 2;
                    else EbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EbtnAction = true;
                }
                else EbtnState = 0;

                // Check Music button state
                if (CheckCollisionPointRec(mousePoint, MbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
                    else MbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
                }
                else MbtnState = 0;

                /*if (btnAction)
                {
                    PlaySound(fxButton);

                    // TODO: Any desired action
                }*/

                // Calculate start button frame rectangle to draw depending on button state
                SsourceRec.y = SbtnState*SframeHeight;
                // Calculate exit button frame rectangle to draw depending on button state
                EsourceRec.y = EbtnState*EframeHeight;
                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;


                if ((CheckCollisionPointRec(mousePoint, SbtnBounds))&&(SbtnState == 2))
                {
                    if (framesCounter > 120){
                        usleep(450000);
                        currentScreen = PLAYER;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EbtnBounds))&&(EbtnState == 2))
                {
                    CloseWindow();
                }
            } break;
            
            case PLAYER:
            {
                // Check 1 Player button state
                if (CheckCollisionPointRec(mousePoint, OnePbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                        OnePbtnState = 2;
                    } 
                    else OnePbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) OnePbtnAction = true;
                }
                else OnePbtnState = 0;

                // Check 2 Player button state
                if (CheckCollisionPointRec(mousePoint, TwoPbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                        TwoPbtnState = 2;
                    } 
                    else TwoPbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) TwoPbtnAction = true;
                }
                else TwoPbtnState = 0;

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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate 1 player button frame rectangle to draw depending on button state
                OnePsourceRec.y = OnePbtnState*OnePframeHeight;
                // Calculate 2 players button frame rectangle to draw depending on button state
                TwoPsourceRec.y = TwoPbtnState*TwoPframeHeight;
                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, OnePbtnBounds))&&(OnePbtnState == 2))
                {
                    numberplayer = ONE;
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = MAP_CHOICE;
                        
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, TwoPbtnBounds))&&(TwoPbtnState == 2))
                {
                    numberplayer = TWO;
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = MAP_CHOICE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;
            
            case MAP_CHOICE:
            {

                /********************************LES MAPS*****************************************/
                // Check MAP_DUCK button state
                if (CheckCollisionPointRec(mousePoint, DbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) DbtnState = 2;
                    else DbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) DbtnAction = true;
                }
                else DbtnState = 0;

                // Check MAP_SQUIDGAME button state
                if (CheckCollisionPointRec(mousePoint, SGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) SGbtnState = 2;
                    else SGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) SGbtnAction = true;
                }
                else SGbtnState = 0;

                // Check MAP_PSYCH button state
                if (CheckCollisionPointRec(mousePoint, PbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) PbtnState = 2;
                    else PbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) PbtnAction = true;
                }
                else PbtnState = 0;

                // Check MAP_POLYTECH button state
                if (CheckCollisionPointRec(mousePoint, PopobtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) PopobtnState = 2;
                    else PopobtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) PopobtnAction = true;
                }
                else PopobtnState = 0;

                // Calculate MAP_DUCK button frame rectangle to draw depending on button state
                DsourceRec.y = DbtnState*DframeHeight;

                // Calculate MAP_SQUIDGAME button frame rectangle to draw depending on button state
                SGsourceRec.y = SGbtnState*SGframeHeight;

                // Calculate MAP_PSYCH button frame rectangle to draw depending on button state
                PsourceRec.y = PbtnState*PframeHeight;

                // Calculate MAP_POLYTECH button frame rectangle to draw depending on button state
                PoposourceRec.y = PopobtnState*PopoframeHeight;

                if ((CheckCollisionPointRec(mousePoint, SGbtnBounds))&&(SGbtnState == 2))
                {
                    map_choice = SquidGame;
                    if (framesCounter > 80){ 
                        usleep(450000);
                        currentScreen = STORY;
                    }
                
                }

                if ((CheckCollisionPointRec(mousePoint, DbtnBounds))&&(DbtnState == 2))
                {
                    map_choice = Duck;
                    if (framesCounter > 80){ 
                        usleep(450000);
                        currentScreen = STORY;
                    }
        
                }

                if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
                {
                    map_choice = Psych;
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = STORY;
                    }
        
                }
                
                if ((CheckCollisionPointRec(mousePoint, PopobtnBounds))&&(PopobtnState == 2))
                {
                    map_choice = Polytech;
                    if (framesCounter > 80){
                        usleep(450000); 
                        currentScreen = STORY;
                    }
        
                }

                /*************************************************************************/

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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;

            case STORY:
            { 

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    usleep(450000);
                    currentScreen = COUNTDOWN;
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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;

            case COUNTDOWN:
            {
                
                framesCounterCuntdown++;

                if (framesCounterCuntdown > 300)
                {
                    framesCounterCuntdown = 0;
                    currentScreen = GAMEPLAY;
                }

            } break;

            case GAMEPLAY:
            {
                // TO COMPLETE !
                if (map_choice == Duck){
                    map_choice = NONE;
                    int page = carte_vodka();
                    if (page == 1){  
                        currentScreen = ENDING;
                    }
                    if (page == 2){  
                        currentScreen = TITLE;
                    }
                }
            

            }break;

            case ENDING:
            {
                // Check Music button state
                if (CheckCollisionPointRec(mousePoint, MbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
                    else MbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
                }
                else MbtnState = 0;
                
                // Check Replay button state
                if (CheckCollisionPointRec(mousePoint, RbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) RbtnState = 2;
                    else RbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) RbtnAction = true;
                }
                else RbtnState = 0;

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;
                
                // Calculate Music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate replay button frame rectangle to draw depending on button state
                RsourceRec.y = RbtnState*RframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                
                if ((CheckCollisionPointRec(mousePoint, RbtnBounds))&&(RbtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(450000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;
            default: break;
        }

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            switch(currentScreen)
            {
                case LOGO:
                {
                    ClearBackground(WHITE);
                    DrawRectangle(screenWidth/2 - 128, screenHeight/2 - 128, 256, 256, BLACK);
                    DrawRectangle(screenWidth/2 - 112, screenHeight/2 - 112, 224, 224, WHITE);
                    DrawText("raylib", screenWidth/2 - 44, screenHeight/2 + 48, 50, BLACK);

                    DrawText("Connecting...", screenWidth/2, screenHeight/2 + 135, 10, GRAY);

                } break;

                case REGLES:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("GAME RULES", 250, 50, 40, PINK);
                    DrawText("BLABLABLAAAAAAAA", 280, 120, 20, WHITE);
                    
                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    DrawText("Press Enter to Pass", 280, 440, 20, WHITE);

                } break;


                case TITLE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Our Game Title", 250, 50, 40, PINK);
                    DrawText("Press START Button !", 280, 120, 20, PINK);
                    //add start button
                    DrawTextureRec(start_button, SsourceRec, (Vector2){ SbtnBounds.x, SbtnBounds.y}, WHITE); // Draw button frame
                    if (SbtnState == 1)
                    {
                        DrawTextureRec(start_button, SsourceRec, (Vector2){ SbtnBounds.x, SbtnBounds.y }, GREEN); // Draw button frame
                    }
                    //add exit button
                    DrawTextureRec(exit_button, EsourceRec, (Vector2){ EbtnBounds.x, EbtnBounds.y }, WHITE); // Draw button frame
                    if (EbtnState == 1)
                    {
                        DrawTextureRec(exit_button, EsourceRec, (Vector2){ EbtnBounds.x, EbtnBounds.y }, GREEN); // Draw button frame
                    }
                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case PLAYER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Choose Player", 250, 50, 40, PINK);
                    
                    //add 1 player button
                    DrawTextureRec(Oneplayer_button, OnePsourceRec, (Vector2){ OnePbtnBounds.x, OnePbtnBounds.y }, WHITE); // Draw button frame
                    if (OnePbtnState == 1)
                    {
                        DrawTextureRec(Oneplayer_button, OnePsourceRec, (Vector2){ OnePbtnBounds.x, OnePbtnBounds.y }, PINK); // Draw button frame
                    }

                    //add 2 players button
                    DrawTextureRec(Twoplayers_button, TwoPsourceRec, (Vector2){ TwoPbtnBounds.x, TwoPbtnBounds.y }, WHITE); // Draw button frame
                    if (TwoPbtnState == 1)
                    {
                        DrawTextureRec(Twoplayers_button, TwoPsourceRec, (Vector2){ TwoPbtnBounds.x, TwoPbtnBounds.y }, BLUE); // Draw button frame
                    }

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;
                case MAP_CHOICE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Choose MAP", 250, 20, 40, PINK);
                    DrawText("Duck Thief MAP", 160, 260, 20, WHITE);
                    DrawText("Squid Game MAP", 460, 260, 20, WHITE);
                    DrawText("Horror MAP", 160, 460, 20, WHITE);
                    DrawText("Polytech MAP", 460, 460, 20, WHITE);

                    //add MAP_DUCK button
                    DrawTextureRec(MAP_DUCK, DsourceRec, (Vector2){ DbtnBounds.x, DbtnBounds.y }, WHITE); // Draw button frame
                    if (DbtnState == 1)
                    {
                        DrawTextureRec(MAP_DUCK, DsourceRec, (Vector2){ DbtnBounds.x, DbtnBounds.y }, DARKGREEN); // Draw button frame
                    }

                    //add MAP_SQUIDGAME button
                    DrawTextureRec(MAP_SQUIDGAME, SGsourceRec, (Vector2){ SGbtnBounds.x, SGbtnBounds.y }, WHITE); // Draw button frame
                    if (SGbtnState == 1)
                    {
                        DrawTextureRec(MAP_SQUIDGAME, SGsourceRec, (Vector2){ SGbtnBounds.x, SGbtnBounds.y }, PINK); // Draw button frame
                    }

                    //add MAP_PSYCH button
                    DrawTextureRec(MAP_PSYCH, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
                    if (PbtnState == 1)
                    {
                        DrawTextureRec(MAP_PSYCH, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKPURPLE); // Draw button frame
                    }

                    //add MAP_POLYTECH button
                    DrawTextureRec(MAP_POLYTECH, PoposourceRec, (Vector2){ PopobtnBounds.x, PopobtnBounds.y }, WHITE); // Draw button frame
                    if (PopobtnState == 1)
                    {
                        DrawTextureRec(MAP_POLYTECH, PoposourceRec, (Vector2){ PopobtnBounds.x, PopobtnBounds.y }, SKYBLUE); // Draw button frame
                    }

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case STORY:
                {

                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);

                    if (map_choice == Duck ){
                        DrawTextureRec(STORY_DUCK, SDsourceRec, (Vector2){ SDbtnBounds.x, SDbtnBounds.y }, WHITE); // Draw background
                    }else if (map_choice == SquidGame){
                        DrawTextureRec(STORY_SQUIDGAME, SSGsourceRec, (Vector2){ SSGbtnBounds.x, SSGbtnBounds.y }, WHITE); // Draw background
                    }else if (map_choice == Psych){
                        DrawTextureRec(STORY_HORROR, SPsourceRec, (Vector2){ SPbtnBounds.x, SPbtnBounds.y }, WHITE); // Draw background
                    }else{
                        DrawTextureRec(STORY_POLYTECH, SPoposourceRec, (Vector2){ SPopobtnBounds.x, SPopobtnBounds.y }, WHITE); // Draw background
                    }

                 
                    DrawText("Once upon a time ...", 250, 20, 40, WHITE);
                    DrawText("PRESS ENTER or TAP to JUMP to START GAME", 250, 450, 20, WHITE);

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case COUNTDOWN:
                {
    
                    DrawTextureRec(countdown_image, CsourceRec, (Vector2){ CbtnBounds.x, CbtnBounds.y }, WHITE); // Draw background
                    if (framesCounterCuntdown <= 60){
                        DrawText("Get Ready !", screenWidth/5.0f, screenHeight/2.0f - 50, 80, BEIGE);
                    }else if (framesCounterCuntdown <= 120){
                        DrawText("3", screenWidth/2.0f - 30, screenHeight/2.0f - 50, 100, BEIGE);
                    }else if (framesCounterCuntdown <= 180){
                        DrawText("2", screenWidth/2.0f -30, screenHeight/2.0f - 50, 100, BEIGE);
                    }else if (framesCounterCuntdown <= 240){
                        DrawText("1", screenWidth/2.0f -20, screenHeight/2.0f - 50 , 100, BEIGE);
                    }else{
                        DrawText("GO!", screenWidth/2.0f-60, screenHeight/2.0f - 50, 100, BEIGE);
                        //DrawText("(PRESS ENTER or TAP to PLAY)", 250, screenHeight/2.0f + 50, 20, BEIGE);
                    }

                } break;


                case GAMEPLAY:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background
                 
                    DrawText("GAMEPLAY SCREEN", 250, 20, 40, PINK);
                    DrawText("PRESS ENTER or TAP to JUMP to ENDING SCREEN", 250, 220, 20, PINK);

                }break;

                case ENDING:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(ImageEnding, EndingsourceRec, (Vector2){ EndingbtnBounds.x, EndingbtnBounds.y }, WHITE); // Draw ending image

                    DrawText("THE END", 300, 60, 40, PINK);

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add replay button
                    DrawTextureRec(replay_button, RsourceRec, (Vector2){ RbtnBounds.x, RbtnBounds.y }, WHITE); // Draw button frame
                    if (RbtnState == 1)
                    {
                        DrawTextureRec(replay_button, RsourceRec, (Vector2){ RbtnBounds.x, RbtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }
                    

                } break;
                default: break;
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------

    //Unloading all loaded data (textures, fonts, audio) here!
    UnloadTexture(Background);  // Unload replay button texture
    UnloadTexture(start_button);  // Unload start button texture
    UnloadTexture(exit_button);  // Unload exit button texture
    UnloadTexture(music_button);  // Unload music button texture
    UnloadTexture(menu_button);  // Unload menu button texture
    UnloadTexture(exitGame_button);  // Unload exit from Game button texture
    UnloadTexture(Oneplayer_button);  // Unload 1 player button texture
    UnloadTexture(Twoplayers_button);  // Unload 2 players button texture
    UnloadTexture(ImageEnding);  // Unload ending image texture
    UnloadTexture(replay_button);  // Unload replay button texture
    UnloadTexture(countdown_image);  // Unload countdown image texture

    UnloadTexture(MAP_DUCK);  // Unload MAP_DUCK image texture
    UnloadTexture(MAP_SQUIDGAME);  // Unload MAP_SQUIDGAME image texture
    UnloadTexture(MAP_PSYCH);  // Unload MAP_PSYCH image texture
    UnloadTexture(MAP_POLYTECH);  // Unload MAP_POLYTECH image texture

    UnloadTexture(STORY_DUCK);  // Unload MAP_DUCK image texture
    UnloadTexture(STORY_SQUIDGAME);  // Unload MAP_SQUIDGAME image texture
    UnloadTexture(STORY_HORROR);  // Unload MAP_PSYCH image texture
    UnloadTexture(STORY_POLYTECH);  // Unload MAP_POLYTECH image texture

    //UnloadSound(fx_start_Button);  // Unload sound

    CloseAudioDevice();     // Close audio device
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
#include "carte_vodka.h"
#include "piege.h"
#include <unistd.h>

//------------------------------------------------------------------------------------------
// Types and Structures Definition
//------------------------------------------------------------------------------------------
typedef enum GameScreen { LOGO = 0, REGLES, TITLE, PLAYER, MAP_CHOICE, STORY, COUNTDOWN, GAMEPLAY, ENDING } GameScreen;

typedef enum NbPlayer { ONE = 1, TWO = 2 } NbPlayer;

typedef enum MAP {Duck, SquidGame, Psych, Polytech, NONE} MAP;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Our Game Menu");
    InitAudioDevice();

    //----------------IMAGES/TEXTURES/SOUNDS-------------------------------------------------------

    //Sound fx_start_Button = LoadSound("resources/buttonfx.wav");   // Load button sound
    Texture2D Background = LoadTexture("./image/menu_images/Background.png"); // Load Background texture
    Texture2D start_button = LoadTexture("./image/menu_images/startButton1.png"); // Load Start button texture
    Texture2D exit_button = LoadTexture("./image/menu_images/exit_button.png"); // Load Exit button texture
    Texture2D menu_button = LoadTexture("./image/menu_images/menu_button.png"); // Load Menu button texture
    Texture2D music_button = LoadTexture("./image/menu_images/music_button.png"); // Load music button texture
    Texture2D exitGame_button = LoadTexture("./image/menu_images/exit_game.png"); // Load Exit from Game button texture
    Texture2D Oneplayer_button = LoadTexture("./image/menu_images/player1_button.png"); // Load 1 player button texture
    Texture2D Twoplayers_button = LoadTexture("./image/menu_images/2player_button.png"); // Load 2 players button texture
    Texture2D ImageEnding = LoadTexture("./image/menu_images/image_ending.png"); // Load Ending image texture
    Texture2D replay_button = LoadTexture("./image/menu_images/replay_button.png"); // Load replay button texture
    Texture2D countdown_image = LoadTexture("./image/menu_images/countdown_image.png"); // Load countdown image texture

    Texture2D MAP_DUCK = LoadTexture("./image/menu_images/MAP_duck.png"); // Load the image of our first map (duck thief) texture
    Texture2D MAP_SQUIDGAME = LoadTexture("./image/menu_images/MAP_Squid.png"); // Load the image of our second map (Squid Game) texture
    Texture2D MAP_PSYCH = LoadTexture("./image/menu_images/MAP_Story3.png"); // Load the image of our 3rd map (Horror Mental Hospital) texture
    Texture2D MAP_POLYTECH = LoadTexture("./image/menu_images/MAP_polytech.png"); // Load the image of our 4th map (Polytech) texture

    Texture2D STORY_DUCK = LoadTexture("./image/menu_images/STORY_DUCK.png"); // Load the image of our first map STORY(duck thief) texture
    Texture2D STORY_SQUIDGAME = LoadTexture("./image/menu_images/STORY_SQUIDGAME.png"); // Load the image of our second map STORY(Squid Game) texture
    Texture2D STORY_HORROR = LoadTexture("./image/menu_images/STORY_HORROR.png"); // Load the image of our 3rd map STORY (Horror Mental Hospital) texture
    Texture2D STORY_POLYTECH = LoadTexture("./image/menu_images/STORY_POLYTECH.png"); // Load the image of our 4th map STORY(Polytech) texture

    // Define frame rectangle for drawing start button
    float SframeHeight = (float)start_button.height;
    Rectangle SsourceRec = { 0, 0, (float)start_button.width, SframeHeight };

    // Define frame rectangle for drawing exit button
    float EframeHeight = (float)exit_button.height;
    Rectangle EsourceRec = { 0, 0, (float)exit_button.width, EframeHeight };

    // Define frame rectangle for drawing menu button
    float MenuframeHeight = (float)menu_button.height;
    Rectangle MenusourceRec = { 0, 0, (float)menu_button.width, MenuframeHeight };

    // Define frame rectangle for drawing music button
    float MframeHeight = (float)music_button.height;
    Rectangle MsourceRec = { 0, 0, (float)music_button.width, MframeHeight };

    // Define frame rectangle for drawing exit from game button
    float EGframeHeight = (float)exitGame_button.height;
    Rectangle EGsourceRec = { 0, 0, (float)exitGame_button.width, EGframeHeight };

    // Define frame rectangle for drawing 1 player button
    float OnePframeHeight = (float)Oneplayer_button.height;
    Rectangle OnePsourceRec = { 0, 0, (float)Oneplayer_button.width, OnePframeHeight };

    // Define frame rectangle for drawing 1 player button
    float TwoPframeHeight = (float)Twoplayers_button.height;
    Rectangle TwoPsourceRec = { 0, 0, (float)Twoplayers_button.width, TwoPframeHeight };

    // Define frame rectangle for drawing the ending image
    float EndingframeHeight = (float)ImageEnding.height;
    Rectangle EndingsourceRec = { 0, 0, (float)ImageEnding.width, EndingframeHeight };

    // Define frame rectangle for drawing replay button
    float RframeHeight = (float)replay_button.height;
    Rectangle RsourceRec = { 0, 0, (float)replay_button.width, RframeHeight };

    // Define frame rectangle for drawing background
    float BframeHeight = (float)Background.height;
    Rectangle BsourceRec = { 0, 0, (float)Background.width, BframeHeight };

    // Define frame rectangle for drawing countown image
    float CframeHeight = (float)countdown_image.height;
    Rectangle CsourceRec = { 0, 0, (float)countdown_image.width, CframeHeight };

    /********************************** MAPS **************************************/

    // Define frame rectangle for drawing MAP_DUCK image
    float DframeHeight = (float)MAP_DUCK.height;
    Rectangle DsourceRec = { 0, 0, (float)MAP_DUCK.width, DframeHeight };

    // Define frame rectangle for drawing MAP_SQUIDGAME image
    float SGframeHeight = (float)MAP_SQUIDGAME.height;
    Rectangle SGsourceRec = { 0, 0, (float)MAP_SQUIDGAME.width, SGframeHeight };

    // Define frame rectangle for drawing MAP_PSYCH image
    float PframeHeight = (float)MAP_PSYCH.height;
    Rectangle PsourceRec = { 0, 0, (float)MAP_PSYCH.width, PframeHeight };

    // Define frame rectangle for drawing MAP_POLYTECH image
    float PopoframeHeight = (float)MAP_POLYTECH.height;
    Rectangle PoposourceRec = { 0, 0, (float)MAP_POLYTECH.width, PopoframeHeight };

    /********************************** MAPS STORY **************************************/

    // Define frame rectangle for drawing MAP_DUCK image
    float SDframeHeight = (float)STORY_DUCK.height;
    Rectangle SDsourceRec = { 0, 0, (float)STORY_DUCK.width, SDframeHeight };

    // Define frame rectangle for drawing MAP_SQUIDGAME image
    float SSGframeHeight = (float)STORY_SQUIDGAME.height;
    Rectangle SSGsourceRec = { 0, 0, (float)STORY_SQUIDGAME.width, SSGframeHeight };

    // Define frame rectangle for drawing MAP_PSYCH image
    float SPframeHeight = (float)STORY_HORROR.height;
    Rectangle SPsourceRec = { 0, 0, (float)STORY_HORROR.width, SPframeHeight };

    // Define frame rectangle for drawing MAP_POLYTECH image
    float SPopoframeHeight = (float)STORY_POLYTECH.height;
    Rectangle SPoposourceRec = { 0, 0, (float)STORY_POLYTECH.width, SPopoframeHeight };





    // Define button bounds on screen
    Rectangle SbtnBounds = { screenWidth/2.0f - start_button.width/2.0f, screenHeight/2.0f - start_button.height/2.0f, (float)start_button.width, SframeHeight }; //Start Button
    Rectangle EbtnBounds = { screenWidth/2.0f - exit_button.width/2.0f, (screenHeight/2.0f - start_button.height/2.0f) + SframeHeight + 20.0f, (float)exit_button.width, EframeHeight };//Exit Button
    Rectangle MbtnBounds = { screenWidth - music_button.width, screenHeight - music_button.height, (float)music_button.width, MframeHeight }; // Music Button
    Rectangle OnePbtnBounds = { screenWidth/4.0f - Oneplayer_button.width/4.0f, screenHeight/2.0f - Oneplayer_button.height/2.0f, (float)Oneplayer_button.width, OnePframeHeight }; // 1 Player Button
    Rectangle TwoPbtnBounds = { screenWidth/1.2f - Twoplayers_button.width/1.2f, screenHeight/2.0f - Twoplayers_button.height/2.0f, (float)Twoplayers_button.width, TwoPframeHeight }; // 2 Players Button
    Rectangle EGbtnBounds = { 0.0f, screenHeight - exitGame_button.height, (float)exitGame_button.width, EGframeHeight }; // Exit Game Button
    Rectangle MenubtnBounds = { exitGame_button.width, screenHeight - menu_button.height, (float)menu_button.width, MenuframeHeight }; // Menu Button
    Rectangle RbtnBounds = { replay_button.width, screenHeight - replay_button.height, (float)replay_button.width, RframeHeight }; // Replay Button
    Rectangle DbtnBounds = { 150, 100, (float)MAP_DUCK.width, DframeHeight }; // MAP_DUCK button
    Rectangle SGbtnBounds = { 450 , 100, (float)MAP_SQUIDGAME.width, SGframeHeight }; // MAP_SQUIDGAME button
    Rectangle PbtnBounds = { 150 , 300, (float)MAP_PSYCH.width, PframeHeight }; // MAP_PSYCH button
    Rectangle PopobtnBounds = { 450 , 300, (float)MAP_POLYTECH.width, PopoframeHeight }; // MAP_POLYTECH button


    //Define the images bounds on screen
    Rectangle EndingbtnBounds = { 0.0f, 0.0f, (float)ImageEnding.width, EndingframeHeight }; // Ending Image
    Rectangle BbtnBounds = { 0.0f, 0.0f, (float)Background.width, BframeHeight }; // Background Image
    Rectangle CbtnBounds = { 0.0f, 0.0f, (float)countdown_image.width, CframeHeight }; // Countdown Image

    Rectangle SDbtnBounds = { 0.0f, 0.0f, (float)STORY_DUCK.width, SDframeHeight }; // Duck Vodka Image
    Rectangle SSGbtnBounds = { 0.0f, 0.0f, (float)STORY_SQUIDGAME.width, SSGframeHeight }; // Squid Game Image
    Rectangle SPbtnBounds = { 0.0f, 0.0f, (float)STORY_HORROR.width, SPframeHeight }; // Horror Mental Hospital Image
    Rectangle SPopobtnBounds = { 0.0f, 0.0f, (float)STORY_POLYTECH.width, SPopoframeHeight }; // Polytech Image
    

    
    int SbtnState = 0;               // Start Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool SbtnAction = false;         // Start Button action should be activated
    int EbtnState = 0;               // Exit Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool EbtnAction = false;         // Exit Button action should be activated
    int MbtnState = 0;               // Music Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MbtnAction = false;         // Music Button action should be activated
    int OnePbtnState = 0;               // 1 player Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool OnePbtnAction = false;         // 1 player Button action should be activated
    int TwoPbtnState = 0;               // 2 players Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool TwoPbtnAction = false;         // 2 players Button action should be activated
    int MenubtnState = 0;               // Menu Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool MenubtnAction = false;         // Menu Button action should be activated
    int EGbtnState = 0;               // Exit Game Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool EGbtnAction = false;         // Exit Game Button action should be activated
    int RbtnState = 0;               // Replay Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool RbtnAction = false;         // Replay Button action should be activated
    int DbtnState = 0;               // MAP_DUCK Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool DbtnAction = false;         // MAP_DUCK Button action should be activated
    int SGbtnState = 0;               // MAP_SQUIDGAME Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool SGbtnAction = false;         // MAP_SQUIDGAME Button action should be activated
    int PbtnState = 0;               // MAP_PSYCH Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PbtnAction = false;         // MAP_PSYCH Button action should be activated
    int PopobtnState = 0;               // MAP_POLYTECH Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool PopobtnAction = false;         // MAP_POLYTECH Button action should be activated


    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

    GameScreen currentScreen = LOGO; 

    NbPlayer numberplayer;

    MAP map_choice;
    
    int framesCounter = 0;          // Useful to count frames
    int framesCounterCuntdown = 0;  // Useful to count frames for our countdown

    SetTargetFPS(60);               // Set desired framerate (frames-per-second)
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        
        mousePoint = GetMousePosition();
        
        SbtnAction = false;
        EbtnAction = false;
        MbtnAction = false;
        OnePbtnAction = false;
        TwoPbtnAction = false;
        MenubtnAction = false;
        EGbtnAction = false;
        RbtnAction = false; 
        DbtnAction = false;
        SGbtnAction = false;
        PbtnAction = false;
        PopobtnAction = false;


        switch (currentScreen)
        {
            case LOGO:
            {

                framesCounter++;    // Count frames

                // Wait for 2 seconds (120 frames) before jumping to REGLES screen
                if (framesCounter > 120)
                {
                    currentScreen = REGLES;
                }
            } break;

            case REGLES:
            {
                // Press enter to change to TITLE screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    usleep(250000);
                    currentScreen = TITLE;
                }
            } break;
            
            case TITLE:
            {
                framesCounter++;
                // Check Start button state
                if (CheckCollisionPointRec(mousePoint, SbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) SbtnState = 2;
                    else SbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) SbtnAction = true;
                }
                else SbtnState = 0;

                // Check Exit button state
                if (CheckCollisionPointRec(mousePoint, EbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EbtnState = 2;
                    else EbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EbtnAction = true;
                }
                else EbtnState = 0;

                // Check Music button state
                if (CheckCollisionPointRec(mousePoint, MbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
                    else MbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
                }
                else MbtnState = 0;

                /*if (btnAction)
                {
                    PlaySound(fxButton);

                    // TODO: Any desired action
                }*/

                // Calculate start button frame rectangle to draw depending on button state
                SsourceRec.y = SbtnState*SframeHeight;
                // Calculate exit button frame rectangle to draw depending on button state
                EsourceRec.y = EbtnState*EframeHeight;
                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;


                if ((CheckCollisionPointRec(mousePoint, SbtnBounds))&&(SbtnState == 2))
                {
                    if (framesCounter > 120){
                        usleep(250000);
                        currentScreen = PLAYER;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EbtnBounds))&&(EbtnState == 2))
                {
                    CloseWindow();
                }
            } break;
            
            case PLAYER:
            {
                // Check 1 Player button state
                if (CheckCollisionPointRec(mousePoint, OnePbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                        OnePbtnState = 2;
                    } 
                    else OnePbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) OnePbtnAction = true;
                }
                else OnePbtnState = 0;

                // Check 2 Player button state
                if (CheckCollisionPointRec(mousePoint, TwoPbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                        TwoPbtnState = 2;
                    } 
                    else TwoPbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) TwoPbtnAction = true;
                }
                else TwoPbtnState = 0;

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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate 1 player button frame rectangle to draw depending on button state
                OnePsourceRec.y = OnePbtnState*OnePframeHeight;
                // Calculate 2 players button frame rectangle to draw depending on button state
                TwoPsourceRec.y = TwoPbtnState*TwoPframeHeight;
                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, OnePbtnBounds))&&(OnePbtnState == 2))
                {
                    numberplayer = ONE;
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = MAP_CHOICE;
                        
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, TwoPbtnBounds))&&(TwoPbtnState == 2))
                {
                    numberplayer = TWO;
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = MAP_CHOICE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;
            
            case MAP_CHOICE:
            {

                /********************************LES MAPS*****************************************/
                // Check MAP_DUCK button state
                if (CheckCollisionPointRec(mousePoint, DbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) DbtnState = 2;
                    else DbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) DbtnAction = true;
                }
                else DbtnState = 0;

                // Check MAP_SQUIDGAME button state
                if (CheckCollisionPointRec(mousePoint, SGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) SGbtnState = 2;
                    else SGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) SGbtnAction = true;
                }
                else SGbtnState = 0;

                // Check MAP_PSYCH button state
                if (CheckCollisionPointRec(mousePoint, PbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) PbtnState = 2;
                    else PbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) PbtnAction = true;
                }
                else PbtnState = 0;

                // Check MAP_POLYTECH button state
                if (CheckCollisionPointRec(mousePoint, PopobtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) PopobtnState = 2;
                    else PopobtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) PopobtnAction = true;
                }
                else PopobtnState = 0;

                // Calculate MAP_DUCK button frame rectangle to draw depending on button state
                DsourceRec.y = DbtnState*DframeHeight;

                // Calculate MAP_SQUIDGAME button frame rectangle to draw depending on button state
                SGsourceRec.y = SGbtnState*SGframeHeight;

                // Calculate MAP_PSYCH button frame rectangle to draw depending on button state
                PsourceRec.y = PbtnState*PframeHeight;

                // Calculate MAP_POLYTECH button frame rectangle to draw depending on button state
                PoposourceRec.y = PopobtnState*PopoframeHeight;

                if ((CheckCollisionPointRec(mousePoint, SGbtnBounds))&&(SGbtnState == 2))
                {
                    map_choice = SquidGame;
                    if (framesCounter > 80){ 
                        usleep(250000);
                        currentScreen = STORY;
                    }
                
                }

                if ((CheckCollisionPointRec(mousePoint, DbtnBounds))&&(DbtnState == 2))
                {
                    map_choice = Duck;
                    if (framesCounter > 80){ 
                        usleep(250000);
                        currentScreen = STORY;
                    }
        
                }

                if ((CheckCollisionPointRec(mousePoint, PbtnBounds))&&(PbtnState == 2))
                {
                    map_choice = Psych;
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = STORY;
                    }
        
                }
                
                if ((CheckCollisionPointRec(mousePoint, PopobtnBounds))&&(PopobtnState == 2))
                {
                    map_choice = Polytech;
                    if (framesCounter > 80){
                        usleep(250000); 
                        currentScreen = STORY;
                    }
        
                }

                /*************************************************************************/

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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;

            case STORY:
            { 

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    usleep(250000);
                    currentScreen = COUNTDOWN;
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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;

            case COUNTDOWN:
            {
                
                framesCounterCuntdown++;

                if (framesCounterCuntdown > 300)
                {
                    framesCounterCuntdown = 0;
                    currentScreen = GAMEPLAY;
                }

            } break;

            case GAMEPLAY:
            {
                // TO COMPLETE !
                if (map_choice == Duck){
                    map_choice = NONE;
                    carte_vodka();
                }

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    usleep(250000);
                    currentScreen = ENDING;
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

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;

                // Calculate music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate menu button frame rectangle to draw depending on button state
                MenusourceRec.y = MenubtnState*MenuframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                if ((CheckCollisionPointRec(mousePoint, MenubtnBounds))&&(MenubtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;

            case ENDING:
            {
                // Check Music button state
                if (CheckCollisionPointRec(mousePoint, MbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) MbtnState = 2;
                    else MbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) MbtnAction = true;
                }
                else MbtnState = 0;
                
                // Check Replay button state
                if (CheckCollisionPointRec(mousePoint, RbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) RbtnState = 2;
                    else RbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) RbtnAction = true;
                }
                else RbtnState = 0;

                // Check Exit Game button state
                if (CheckCollisionPointRec(mousePoint, EGbtnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) EGbtnState = 2;
                    else EGbtnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) EGbtnAction = true;
                }
                else EGbtnState = 0;
                
                // Calculate Music button frame rectangle to draw depending on button state
                MsourceRec.y = MbtnState*MframeHeight;
                // Calculate replay button frame rectangle to draw depending on button state
                RsourceRec.y = RbtnState*RframeHeight;
                // Calculate exit game button frame rectangle to draw depending on button state
                EGsourceRec.y = EGbtnState*EGframeHeight;

                
                if ((CheckCollisionPointRec(mousePoint, RbtnBounds))&&(RbtnState == 2))
                {
                    if (framesCounter > 80){
                        usleep(250000);
                        currentScreen = TITLE;
                    }
                }
                if ((CheckCollisionPointRec(mousePoint, EGbtnBounds))&&(EGbtnState == 2))
                {
                    CloseWindow();
                }

            } break;
            default: break;
        }

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            switch(currentScreen)
            {
                case LOGO:
                {
                    ClearBackground(WHITE);
                    DrawRectangle(screenWidth/2 - 128, screenHeight/2 - 128, 256, 256, BLACK);
                    DrawRectangle(screenWidth/2 - 112, screenHeight/2 - 112, 224, 224, WHITE);
                    DrawText("raylib", screenWidth/2 - 44, screenHeight/2 + 48, 50, BLACK);

                    DrawText("Connecting...", screenWidth/2, screenHeight/2 + 135, 10, GRAY);

                } break;

                case REGLES:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("GAME RULES", 250, 50, 40, PINK);
                    DrawText("BLABLABLAAAAAAAA", 280, 120, 20, WHITE);
                    
                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    DrawText("Press Enter to Pass", 280, 440, 20, WHITE);

                } break;


                case TITLE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Our Game Title", 250, 50, 40, PINK);
                    DrawText("Press START Button !", 280, 120, 20, PINK);
                    //add start button
                    DrawTextureRec(start_button, SsourceRec, (Vector2){ SbtnBounds.x, SbtnBounds.y}, WHITE); // Draw button frame
                    if (SbtnState == 1)
                    {
                        DrawTextureRec(start_button, SsourceRec, (Vector2){ SbtnBounds.x, SbtnBounds.y }, GREEN); // Draw button frame
                    }
                    //add exit button
                    DrawTextureRec(exit_button, EsourceRec, (Vector2){ EbtnBounds.x, EbtnBounds.y }, WHITE); // Draw button frame
                    if (EbtnState == 1)
                    {
                        DrawTextureRec(exit_button, EsourceRec, (Vector2){ EbtnBounds.x, EbtnBounds.y }, GREEN); // Draw button frame
                    }
                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case PLAYER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Choose Player", 250, 50, 40, PINK);
                    
                    //add 1 player button
                    DrawTextureRec(Oneplayer_button, OnePsourceRec, (Vector2){ OnePbtnBounds.x, OnePbtnBounds.y }, WHITE); // Draw button frame
                    if (OnePbtnState == 1)
                    {
                        DrawTextureRec(Oneplayer_button, OnePsourceRec, (Vector2){ OnePbtnBounds.x, OnePbtnBounds.y }, PINK); // Draw button frame
                    }

                    //add 2 players button
                    DrawTextureRec(Twoplayers_button, TwoPsourceRec, (Vector2){ TwoPbtnBounds.x, TwoPbtnBounds.y }, WHITE); // Draw button frame
                    if (TwoPbtnState == 1)
                    {
                        DrawTextureRec(Twoplayers_button, TwoPsourceRec, (Vector2){ TwoPbtnBounds.x, TwoPbtnBounds.y }, BLUE); // Draw button frame
                    }

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;
                case MAP_CHOICE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background

                    DrawText("Choose MAP", 250, 20, 40, PINK);
                    DrawText("Duck Thief MAP", 160, 260, 20, WHITE);
                    DrawText("Squid Game MAP", 460, 260, 20, WHITE);
                    DrawText("Horror MAP", 160, 460, 20, WHITE);
                    DrawText("Polytech MAP", 460, 460, 20, WHITE);

                    //add MAP_DUCK button
                    DrawTextureRec(MAP_DUCK, DsourceRec, (Vector2){ DbtnBounds.x, DbtnBounds.y }, WHITE); // Draw button frame
                    if (DbtnState == 1)
                    {
                        DrawTextureRec(MAP_DUCK, DsourceRec, (Vector2){ DbtnBounds.x, DbtnBounds.y }, DARKGREEN); // Draw button frame
                    }

                    //add MAP_SQUIDGAME button
                    DrawTextureRec(MAP_SQUIDGAME, SGsourceRec, (Vector2){ SGbtnBounds.x, SGbtnBounds.y }, WHITE); // Draw button frame
                    if (SGbtnState == 1)
                    {
                        DrawTextureRec(MAP_SQUIDGAME, SGsourceRec, (Vector2){ SGbtnBounds.x, SGbtnBounds.y }, PINK); // Draw button frame
                    }

                    //add MAP_PSYCH button
                    DrawTextureRec(MAP_PSYCH, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, WHITE); // Draw button frame
                    if (PbtnState == 1)
                    {
                        DrawTextureRec(MAP_PSYCH, PsourceRec, (Vector2){ PbtnBounds.x, PbtnBounds.y }, DARKPURPLE); // Draw button frame
                    }

                    //add MAP_POLYTECH button
                    DrawTextureRec(MAP_POLYTECH, PoposourceRec, (Vector2){ PopobtnBounds.x, PopobtnBounds.y }, WHITE); // Draw button frame
                    if (PopobtnState == 1)
                    {
                        DrawTextureRec(MAP_POLYTECH, PoposourceRec, (Vector2){ PopobtnBounds.x, PopobtnBounds.y }, SKYBLUE); // Draw button frame
                    }

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case STORY:
                {

                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);

                    if (map_choice == Duck ){
                        DrawTextureRec(STORY_DUCK, SDsourceRec, (Vector2){ SDbtnBounds.x, SDbtnBounds.y }, WHITE); // Draw background
                    }else if (map_choice == SquidGame){
                        DrawTextureRec(STORY_SQUIDGAME, SSGsourceRec, (Vector2){ SSGbtnBounds.x, SSGbtnBounds.y }, WHITE); // Draw background
                    }else if (map_choice == Psych){
                        DrawTextureRec(STORY_HORROR, SPsourceRec, (Vector2){ SPbtnBounds.x, SPbtnBounds.y }, WHITE); // Draw background
                    }else{
                        DrawTextureRec(STORY_POLYTECH, SPoposourceRec, (Vector2){ SPopobtnBounds.x, SPopobtnBounds.y }, WHITE); // Draw background
                    }

                 
                    DrawText("Once upon a time ...", 250, 20, 40, WHITE);
                    DrawText("PRESS ENTER or TAP to JUMP to START GAME", 250, 450, 20, WHITE);

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case COUNTDOWN:
                {
    
                    DrawTextureRec(countdown_image, CsourceRec, (Vector2){ CbtnBounds.x, CbtnBounds.y }, WHITE); // Draw background
                    if (framesCounterCuntdown <= 60){
                        DrawText("Get Ready !", screenWidth/5.0f, screenHeight/2.0f - 50, 80, BEIGE);
                    }else if (framesCounterCuntdown <= 120){
                        DrawText("3", screenWidth/2.0f - 30, screenHeight/2.0f - 50, 100, BEIGE);
                    }else if (framesCounterCuntdown <= 180){
                        DrawText("2", screenWidth/2.0f -30, screenHeight/2.0f - 50, 100, BEIGE);
                    }else if (framesCounterCuntdown <= 240){
                        DrawText("1", screenWidth/2.0f -20, screenHeight/2.0f - 50 , 100, BEIGE);
                    }else{
                        DrawText("GO!", screenWidth/2.0f-60, screenHeight/2.0f - 50, 100, BEIGE);
                        //DrawText("(PRESS ENTER or TAP to PLAY)", 250, screenHeight/2.0f + 50, 20, BEIGE);
                    }

                } break;


                case GAMEPLAY:
                {
                    // TODO: Draw GAMEPLAY screen here!
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(Background, BsourceRec, (Vector2){ BbtnBounds.x, BbtnBounds.y }, WHITE); // Draw background
                 
                    DrawText("GAMEPLAY SCREEN", 250, 20, 40, PINK);
                    DrawText("PRESS ENTER or TAP to JUMP to ENDING SCREEN", 250, 220, 20, PINK);

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add menu button
                    DrawTextureRec(menu_button, MenusourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, WHITE); // Draw button frame
                    if (MenubtnState == 1)
                    {
                        DrawTextureRec(menu_button, MsourceRec, (Vector2){ MenubtnBounds.x, MenubtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }

                } break;

                case ENDING:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, DARKBLUE);
                    DrawTextureRec(ImageEnding, EndingsourceRec, (Vector2){ EndingbtnBounds.x, EndingbtnBounds.y }, WHITE); // Draw ending image

                    DrawText("THE END", 300, 60, 40, PINK);

                    //add music button
                    DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, WHITE); // Draw button frame
                    if (MbtnState == 1)
                    {
                        DrawTextureRec(music_button, MsourceRec, (Vector2){ MbtnBounds.x, MbtnBounds.y }, RED); // Draw button frame
                    }

                    //add replay button
                    DrawTextureRec(replay_button, RsourceRec, (Vector2){ RbtnBounds.x, RbtnBounds.y }, WHITE); // Draw button frame
                    if (RbtnState == 1)
                    {
                        DrawTextureRec(replay_button, RsourceRec, (Vector2){ RbtnBounds.x, RbtnBounds.y }, RED); // Draw button frame
                    }

                    //add exit game button
                    DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, WHITE); // Draw button frame
                    if (EGbtnState == 1)
                    {
                        DrawTextureRec(exitGame_button, EGsourceRec, (Vector2){ EGbtnBounds.x, EGbtnBounds.y }, RED); // Draw button frame
                    }
                    

                } break;
                default: break;
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------

    //Unloading all loaded data (textures, fonts, audio) here!
    UnloadTexture(Background);  // Unload replay button texture
    UnloadTexture(start_button);  // Unload start button texture
    UnloadTexture(exit_button);  // Unload exit button texture
    UnloadTexture(music_button);  // Unload music button texture
    UnloadTexture(menu_button);  // Unload menu button texture
    UnloadTexture(exitGame_button);  // Unload exit from Game button texture
    UnloadTexture(Oneplayer_button);  // Unload 1 player button texture
    UnloadTexture(Twoplayers_button);  // Unload 2 players button texture
    UnloadTexture(ImageEnding);  // Unload ending image texture
    UnloadTexture(replay_button);  // Unload replay button texture
    UnloadTexture(countdown_image);  // Unload countdown image texture

    UnloadTexture(MAP_DUCK);  // Unload MAP_DUCK image texture
    UnloadTexture(MAP_SQUIDGAME);  // Unload MAP_SQUIDGAME image texture
    UnloadTexture(MAP_PSYCH);  // Unload MAP_PSYCH image texture
    UnloadTexture(MAP_POLYTECH);  // Unload MAP_POLYTECH image texture

    UnloadTexture(STORY_DUCK);  // Unload MAP_DUCK image texture
    UnloadTexture(STORY_SQUIDGAME);  // Unload MAP_SQUIDGAME image texture
    UnloadTexture(STORY_HORROR);  // Unload MAP_PSYCH image texture
    UnloadTexture(STORY_POLYTECH);  // Unload MAP_POLYTECH image texture

    //UnloadSound(fx_start_Button);  // Unload sound

    CloseAudioDevice();     // Close audio device
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}