#include "raylib.h"
#include <stdlib.h>

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Sol qui s'ecroule");

    // On découpe le sol en plusieurs blocs
    const int nbBlocs = 100;
    const int largeurBloc = screenWidth / nbBlocs;
    const int hauteurBloc = 70;

    Rectangle blocs[nbBlocs];
    float vitesses[nbBlocs];
    float delais[nbBlocs];
    float timer = 0.0f;

    int centre = nbBlocs / 2; //centre est le bloc du centre 
    bool solTombe = false;

    // Fonction interne pour reset le sol
    void resetSol()
    {
        timer = 0.0f;
        solTombe = false;

        for (int i = 0; i < nbBlocs; i++) {

            blocs[i] = (Rectangle){ i * largeurBloc, 300, largeurBloc, hauteurBloc };

            vitesses[i] = 20.0f + (float)(i % 5);

            int distance = abs(i - centre);
            delais[i] = distance * 0.15f;
        }
    }

    // Initialisation des blocs
    resetSol();

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Déclenche l’écroulement
        if (IsKeyPressed(KEY_ENTER)) {
            solTombe = true;
        }

        // <<< Ajout : régénération au clavier
        if (IsKeyPressed(KEY_R)) {
            resetSol();
        }

        // Chute progressive des blocs
        if (solTombe) {
            timer += GetFrameTime();

            for (int i = 0; i < nbBlocs; i++) {
                if (timer >= delais[i]) {
                    blocs[i].y += vitesses[i];
                }
            }
        }

        // --- AFFICHAGE ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int i = 0; i < nbBlocs; i++) {
            Color c = (Color){ 100, 100, 100, 255 };
            DrawRectangleRec(blocs[i], c);
            DrawRectangleLines(blocs[i].x, blocs[i].y, blocs[i].width, blocs[i].height, BLACK);
        }

        DrawText("ENTREE = Effondrer   |   R = Regenerer le sol",
                 10, 10, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
