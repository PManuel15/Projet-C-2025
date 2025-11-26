#include "raylib.h"

//------------------------------------------------------------------------------------------
// Types and Structures Definition
//------------------------------------------------------------------------------------------
typedef enum GameScreen { LOGO = 0, TITLE, NB_PLAYER, PLAYER, MAP_CHOICE, COUNTDOWN, GAMEPLAY, ENDING } GameScreen;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Our Game Menu");

    GameScreen currentScreen = LOGO;

    // TODO: Initialize all required variables and load all required data here!

    int framesCounter = 0;          // Useful to count frames

    SetTargetFPS(60);               // Set desired framerate (frames-per-second)
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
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
                // TODO: Update TITLE screen variables here!

                // Press enter to change to GAMEPLAY screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = NB_PLAYER;
                }
            } break;
            case NB_PLAYER:
            {
                // TODO: Update TITLE screen variables here!

                // Press enter to change to GAMEPLAY screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = PLAYER;
                }
            } break;
            case PLAYER:
            {
                // TODO: Update GAMEPLAY screen variables here!

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = MAP_CHOICE;
                }
            } break;
            case MAP_CHOICE:
            {
                // TODO: Update GAMEPLAY screen variables here!

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = COUNTDOWN;
                }
            } break;
            case COUNTDOWN:
            {
                // TODO: Update COUNTDOWN screen variables here!

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = GAMEPLAY;
                }
            } break;
            case GAMEPLAY:
            {
                // TODO: Update GAMEPLAY screen variables here!

                // Press enter to change to ENDING screen
                if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
                {
                    currentScreen = ENDING;
                }
            } break;
            case ENDING:
            {
                // TODO: Update ENDING screen variables here!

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
                    DrawRectangle(0, 0, screenWidth, screenHeight, PINK);
                    DrawText("Our Game Title", 200, 20, 40, VIOLET);
                    DrawText("START", 200, 240, 20, VIOLET);
                    //add start logo

                } break;
                case NB_PLAYER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, PINK);
                    DrawText("Player", 200, 20, 40, VIOLET);
                    DrawText("1 Player", 200, 220, 20, VIOLET);
                    DrawText("2 Players", 200, 300, 20, VIOLET);

                } break;
                case PLAYER:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,PINK);
                    DrawText("Choose Player", 200, 20, 40, VIOLET);
                    DrawText("Soldier", 200, 220, 30, VIOLET);
                    DrawText("Runner", 200, 300, 30, VIOLET);

                } break;
                case MAP_CHOICE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,PINK);
                    DrawText("Choose MAP", 200, 20, 40, VIOLET);
                    DrawText("Name MAP 1", 200, 100, 20, VIOLET);
                    DrawText("Name MAP 2", 200, 200, 20, VIOLET);
                    DrawText("Name MAP 3", 200, 300, 20, VIOLET);
                    DrawText("Name MAP 4", 200, 400, 20, VIOLET);

                } break;

                case COUNTDOWN:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight,PINK);
                    DrawText("Get Ready !", 200, 20, 40, VIOLET);
                    DrawText("3...2...1", 200, 220, 20, VIOLET);

                } break;
                case GAMEPLAY:
                {
                    // TODO: Draw GAMEPLAY screen here!
                    DrawRectangle(0, 0, screenWidth, screenHeight, PINK);
                    DrawText("GAMEPLAY SCREEN", 200, 20, 40, VIOLET);
                    DrawText("PRESS ENTER or TAP to JUMP to ENDING SCREEN", 200, 220, 20, VIOLET);

                } break;
                case ENDING:
                {
                    // TODO: Draw ENDING screen here!
                    DrawRectangle(0, 0, screenWidth, screenHeight, PINK);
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

    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}