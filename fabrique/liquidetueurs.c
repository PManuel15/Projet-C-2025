#include "raylib.h"

#include <stdlib.h>         // pour utiliser calloc() et free()
#include <math.h>           // pour les fonctions mathématiques :  cosf(), sinf()

#define MAX_PARTICLES 20 // Nombre max de particules 


// Structure pour les types de particules

typedef enum ParticleType {
    WATER = 0,
    SMOKE, 
    FIRE,
    PETROLEUM
} ParticleType;

static const char particleTypeNames[4][10] = { "WATER", "SMOKE", "FIRE", "PETROLEUM"};  // tableau des exemples de particules éjéctées 


// structure pour les différentes propriétés des particules

typedef struct Particle {
    ParticleType type;      // Type de particules (eau,fumée, feu, pétrole)
    Vector2 position;       // Position de la particule sur le screen
    Vector2 velocity;       // La vitesse de la particule actuelle et sa direction 
    float radius;           // Rayon (taille) de la particule
    Color color;            // Couleur de la particule 

    float lifeTime;         // Temps de vie de la particule
    bool alive;             // on regarde si la particule est vivante 
} Particle;


// structure pour stocker des particules actives dans une file de particule avec le FIFO

typedef struct CircularBuffer {
    int head;               // Index pour la prochaine écriture (où on écrit la prochaine donnée)
    int tail;               // Index pour la procahine lecture (où on lit la prochaine donnée)
    Particle *buffer;       // liste contenant le buffer des particules 
} CircularBuffer;


// Déclaration des fonctions

static void EmitParticle(CircularBuffer *circularBuffer, Vector2 emitterPosition, ParticleType type);
static Particle *AddToCircularBuffer(CircularBuffer *circularBuffer);
static void UpdateParticles(CircularBuffer *circularBuffer, int screenWidth, int screenHeight);
static void UpdateCircularBuffer(CircularBuffer *circularBuffer);
static void DrawParticles(CircularBuffer *circularBuffer); ;


// main de notre programme 

int main(void)
{    
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Obstacles : liquide qui tombe sur le joueur");

    // Definition des particules 
    Particle *particles = (Particle*)RL_CALLOC(MAX_PARTICLES, sizeof(Particle)); // Tableau de particules 
    CircularBuffer circularBuffer = { 0, 0, particles };

    // Paramètre d'émissions des particules 

    int emissionRate = -2;   // Négatif : une particule toutes les -X frames donc  en positif -> une particule toutes les X frames pour notre cas 
    ParticleType currentType = WATER;
    Vector2 emitterPosition = { screenWidth/2.0f, screenHeight/2.0f };

    SetTargetFPS(60);     // le jeu tourne à 60 images par secondes       

    // Boucle principale du jeu 
    while (!WindowShouldClose())    // on continue la boucle tant que la fenêtre n'est pâs fermée
    {
        // Mise à jour et émissions de nouvelles particules :
        // si emissionRate vaut 1 -> une particule est créée à chaque frame 
        // si emissionRate < 0 -> une particule est créée toutes les x images 
        // si emissionRate > 0 -> on crée emissionRate+1 particules chaque frame
       
        if (emissionRate < 0)
        {
            if (rand()%(-emissionRate) == 0) EmitParticle(&circularBuffer, emitterPosition, currentType);
        }
        else
        {
            for (int i = 0; i <= emissionRate; i++) EmitParticle(&circularBuffer, emitterPosition, currentType);
        }

        // Mise à jour des paramètres de chaque particule (position, vitesse, durée de vie, ...etc)
        UpdateParticles(&circularBuffer, screenWidth, screenHeight);

        // Suppression des particules mortes du buffer circulaire 
        UpdateCircularBuffer(&circularBuffer);

        // Modifier la fréquence de particules en l'augmentant ou en la diminuant (flèche Haut/Bas)
        if (IsKeyPressed(KEY_UP)) emissionRate++;
        if (IsKeyPressed(KEY_DOWN)) emissionRate--;

        // Modifie le type de particules (flèche Gauche/Droite)
        if (IsKeyPressed(KEY_RIGHT)) 
             currentType = (currentType == PETROLEUM)? WATER : currentType + 1;
        if (IsKeyPressed(KEY_LEFT)) 
             currentType = (currentType == WATER) ? PETROLEUM : currentType - 1;

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) emitterPosition = GetMousePosition();
        
        // Graphisme
    
        BeginDrawing();

            ClearBackground(RAYWHITE); 

            // Appel de la fonction pour dessiner toutes les particules 
            DrawParticles(&circularBuffer);

            // Dessin de l'interface utilisateur et des instructyions
            DrawRectangle(5, 5, 315, 75, Fade(SKYBLUE, 0.5f));
            DrawRectangleLines(5, 5, 315, 75, BLUE);

            DrawText("CONTROLS:", 15, 15, 10, BLACK);
            DrawText("UP/DOWN: Change Particle Emission Rate", 15, 35, 10, BLACK);
            DrawText("LEFT/RIGHT: Change Particle Type (Water, Smoke, Fire, petroleum)", 15, 55, 10, BLACK);

            if (emissionRate < 0) DrawText(TextFormat("Particles every %d frames | Type: %s", -emissionRate, particleTypeNames[currentType]), 15, 95, 10, DARKGRAY);
            else DrawText(TextFormat("%d Particles per frame | Type: %s", emissionRate + 1, particleTypeNames[currentType]), 15, 95, 10, DARKGRAY);

            DrawFPS(screenWidth - 80, 10);

        EndDrawing();
        
    }
    
    RL_FREE(particles);     // Données de la liste des particules libérée 

    CloseWindow();          // Ferme la fenêtre actuelle 
    

    return 0;
}


// Corps des fonctions déclarées plus haut 

static void EmitParticle(CircularBuffer *circularBuffer, Vector2 emitterPosition, ParticleType type)
{
    Particle *newParticle = AddToCircularBuffer(circularBuffer);

    // Si le buffer est plein on ne créé pas de nouvelles particules 
    if (newParticle != NULL)
    {
        newParticle->position = emitterPosition;
        newParticle->alive = true;
        newParticle->lifeTime = 0.0f;
        newParticle->type = type;
        float speed = (float)(rand()%10)/5.0f;
        switch (type)        // teste la valeur de type 
        {
            case WATER:      // on éxécute ca si type vaut WATER 
            {
                newParticle->radius = 5.0f;
                newParticle->color = BLUE;
            } break;
            case SMOKE:
            {
                newParticle->radius = 7.0f;
                newParticle->color = GRAY;
            } break;
            case PETROLEUM: 
            {
                newParticle->radius = 5.0f;
                newParticle->color = BLACK;
            } break; 
            case FIRE:
            {
                newParticle->radius = 10.0f;
                newParticle->color = YELLOW;
                speed /= 10.0f;
            } break;
            default: break;
        }

        float direction = (float)(rand()%360);
        newParticle->velocity = (Vector2){ speed*cosf(direction*DEG2RAD), speed*sinf(direction*DEG2RAD) };
    }
}

static Particle *AddToCircularBuffer(CircularBuffer *circularBuffer)
{
    Particle *particle = NULL;

    // On regarde si le buffer (nuage de particules) est plein 
    if (((circularBuffer->head + 1)%MAX_PARTICLES) != circularBuffer->tail)
    {
        // on ajoute une nouvelle particule à la tête puis on incrémente l'index "head" pour la prochaine insertion
        particle = &circularBuffer->buffer[circularBuffer->head];
        circularBuffer->head = (circularBuffer->head + 1)%MAX_PARTICLES;
    }

    return particle;
}

static void UpdateParticles(CircularBuffer *circularBuffer, int screenWidth, int screenHeight)
{
    for (int i = circularBuffer->tail; i != circularBuffer->head; i = (i + 1)%MAX_PARTICLES)
    {
        // Mise à jour de la vie des particules et de leur positions 
        circularBuffer->buffer[i].lifeTime += 1.0f/60.0f; // 60 FPS (image par secondes) -> 1/60 seconde par frame

        switch (circularBuffer->buffer[i].type)
        {
            case WATER:
            case PETROLEUM:
            {
                circularBuffer->buffer[i].position.x += circularBuffer->buffer[i].velocity.x;
                circularBuffer->buffer[i].velocity.y +=  (circularBuffer->buffer[i].type == WATER) ? 0.2f : 0.1f; // Gravité    
                circularBuffer->buffer[i].position.y += circularBuffer->buffer[i].velocity.y;

                if (circularBuffer->buffer[i].type == PETROLEUM){
                    circularBuffer->buffer[i].radius += 0.2f; 
                }
                    
            } break;


            case SMOKE:
            case FIRE: 
            {
               circularBuffer->buffer[i].position.x += circularBuffer->buffer[i].velocity.x;

                if(circularBuffer->buffer[i].type == SMOKE){
                
                    circularBuffer->buffer[i].velocity.y -= 0.05f;  // Remonte
                    circularBuffer->buffer[i].position.y += circularBuffer->buffer[i].velocity.y;
                    circularBuffer->buffer[i].radius += 0.5f;       // Fumée s'agrandit
                    circularBuffer->buffer[i].color.a -= 4;         // Fumée disparaît progressivement

                    if(circularBuffer->buffer[i].color.a < 4) 
                        circularBuffer->buffer[i].alive = false;
                   }

                if(circularBuffer->buffer[i].type == FIRE){
                
                    circularBuffer->buffer[i].position.x += cosf(circularBuffer->buffer[i].lifeTime*215.0f);
                    circularBuffer->buffer[i].velocity.y -= 0.05f;  // Remonte
                    circularBuffer->buffer[i].position.y += circularBuffer->buffer[i].velocity.y;
                    circularBuffer->buffer[i].radius -= 0.15f;      // Le feu rétrécit
                    circularBuffer->buffer[i].color.g -= 3;

                    if(circularBuffer->buffer[i].radius <= 0.02f) 
                        circularBuffer->buffer[i].alive = false;
                }
            } break;

            default: break;
        }

        //  Désactive la particule lorsqu'elle sort de l'écran
        Vector2 center = circularBuffer->buffer[i].position;
        float radius = circularBuffer->buffer[i].radius;

        if ((center.x < -radius) || (center.x > (screenWidth + radius)) ||
            (center.y < -radius) || (center.y > (screenHeight + radius)))
        {
            circularBuffer->buffer[i].alive = false;
        }
    }
}

static void UpdateCircularBuffer(CircularBuffer *circularBuffer)
{
    // Parcourt le buffer circulaire et déplace le tail pour ignorer les particules qui ne sont plus actives
    while ((circularBuffer->tail != circularBuffer->head) && !circularBuffer->buffer[circularBuffer->tail].alive)
    {
        circularBuffer->tail = (circularBuffer->tail + 1)%MAX_PARTICLES;
    }
}

static void DrawParticles(CircularBuffer *circularBuffer)
{
    for (int i = circularBuffer->tail; i != circularBuffer->head; i = (i + 1)%MAX_PARTICLES)
    {
        if (circularBuffer->buffer[i].alive)
        {
            DrawCircleV(circularBuffer->buffer[i].position,
                        circularBuffer->buffer[i].radius,
                        circularBuffer->buffer[i].color);
        }
    }
}