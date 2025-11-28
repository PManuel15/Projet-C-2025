#include "raylib.h"

//------------------------------------------------------------------------------------------
// Types and Structures Definition
//------------------------------------------------------------------------------------------
typedef enum GameScreen { LOGO = 0, TITLE, PLAYER, MAP_CHOICE, COUNTDOWN, GAMEPLAY, ENDING } GameScreen;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    //----------------START BUTTON-------------------------------------------------------
    InitWindow(screenWidth, screenHeight, "Our Game Menu");
    InitAudioDevice();

    //Sound fx_start_Button = LoadSound("resources/buttonfx.wav");   // Load button sound
    Texture2D start_button = LoadTexture("/Users/macair/Desktop/startButton.png"); // Load button texture
    
    // Define frame rectangle for drawing
    float frameHeight = (float)start_button.height;
    Rectangle sourceRec = { 0, 0, (float)start_button.width, frameHeight };

    // Define button bounds on screen
    Rectangle btnBounds = { screenWidth/2.0f - start_button.width/2.0f, screenHeight/2.0f - start_button.height/2.0f, (float)start_button.width, frameHeight };

    int btnState = 0;               // Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool btnAction = false;         // Button action should be activated

    Vector2 mousePoint = { 0.0f, 0.0f }; // IMPORTANT POUR NOUS GUIDER

    GameScreen currentScreen = LOGO;
    
    int framesCounter = 0;          // Useful to count frames

    SetTargetFPS(60);               // Set desired framerate (frames-per-second)
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        
        mousePoint = GetMousePosition();
        btnAction = false;

        switch (currentScreen)
        {
            case LOGO:
            {
                // TODO: Update LOGO screen variables here!

                framesCounter++;    // Count frames

                // Wait for 2 seconds (120 frames) before jumping to TITLE screen
                if (framesCounter > 120)
                {
                    currentScreen = TITLE;
                }
            } break;
            case TITLE:
            {
                // Check button state
                if (CheckCollisionPointRec(mousePoint, btnBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState = 2;
                    else btnState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) btnAction = true;
                }
                else btnState = 0;

                /*if (btnAction)
                {
                    PlaySound(fxButton);

                    // TODO: Any desired action
                }*/

                // Calculate button frame rectangle to draw depending on button state
                sourceRec.y = btnState*frameHeight;

                if (btnState == 2)
                {
                    currentScreen = PLAYER;
                }
            } break;
            case PLAYER:
            {
                // TO COMPLETE ! 

                // Press enter to change to MAP_CHOICE screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = MAP_CHOICE;
                }
            } break;
            case MAP_CHOICE:
            {
                // TO COMPLETE ! 

                // Press enter to change to COUNTDOWN screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = COUNTDOWN;
                }
            } break;
            case COUNTDOWN:
            {

                // TO COMPLETE ! 

                // Press enter to change to GAMEPLAY screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = GAMEPLAY;
                }
            } break;
            case GAMEPLAY:
            {
                // TO COMPLETE ! 

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = ENDING;
                }
            } break;
            case ENDING:
            {
                // TO COMPLETE ! 
                // Press enter to return to TITLE screen / the game ended so we will restart; if u want to stop playing u click on exit 
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = TITLE;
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

                    DrawText("Connecting...", 350, 370, 10, GRAY);

                } break;
                case TITLE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, SKYBLUE);
                    //ClearBackground(PINK);
                    DrawText("Our Game Title", 250, 20, 40, VIOLET);
                    DrawText("Press START Button !", 280, 340, 20, VIOLET);
                    //add start button
                    DrawTextureRec(start_button, sourceRec, (Vector2){ btnBounds.x, btnBounds.y }, SKYBLUE); // Draw button frame
                    if (btnState == 1)
                    {
                        DrawTextureRec(start_button, sourceRec, (Vector2){ btnBounds.x, btnBounds.y }, BLUE); // Draw button frame
                    }
                    

                } break;
                case PLAYER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, SKYBLUE);
                    DrawText("Player", 200, 20, 40, VIOLET);
                    DrawText("1 Player", 200, 220, 20, VIOLET);
                    DrawText("2 Players", 200, 300, 20, VIOLET);

                } break;
                case MAP_CHOICE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,SKYBLUE);
                    DrawText("Choose MAP", 200, 20, 40, VIOLET);
                    DrawText("Name MAP 1", 200, 100, 20, VIOLET);
                    DrawText("Name MAP 2", 200, 200, 20, VIOLET);
                    DrawText("Name MAP 3", 200, 300, 20, VIOLET);
                    DrawText("Name MAP 4", 200, 400, 20, VIOLET);

                } break;

                case COUNTDOWN:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,SKYBLUE);
                    DrawText("Get Ready !", 200, 20, 40, VIOLET);
                    DrawText("3...2...1", 200, 220, 20, VIOLET);

                } break;
                case GAMEPLAY:
                {
                    // TODO: Draw GAMEPLAY screen here!
                    DrawRectangle(0, 0, screenWidth, screenHeight, SKYBLUE);
                    DrawText("GAMEPLAY SCREEN", 200, 20, 40, VIOLET);
                    DrawText("PRESS ENTER or TAP to JUMP to ENDING SCREEN", 200, 220, 20, VIOLET);

                } break;
                case ENDING:
                {
                    // TODO: Draw ENDING screen here!
                    DrawRectangle(0, 0, screenWidth, screenHeight, SKYBLUE);
                    DrawText("ENDING SCREEN", 200, 20, 40, VIOLET);
                    DrawText("PRESS ENTER or TAP to RETURN to TITLE SCREEN", 200, 220, 20, VIOLET);

                } break;
                default: break;
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------

    // TODO: Unload all loaded data (textures, fonts, audio) here!
    UnloadTexture(start_button);  // Unload button texture
    //UnloadSound(fx_start_Button);  // Unload sound

    CloseAudioDevice();     // Close audio device
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}