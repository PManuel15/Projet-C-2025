#ifndef LIQUIDETUEURS
#define LIQUIDETUEURS
#define MAX_PARTICLES 100 // Nombre max de particules

// Structure pour les types de particules
typedef enum ParticleType {
    WATER = 0,
    SMOKE,
    FIRE,
    PETROLEUM
} ParticleType;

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
    Particle *particles;       // liste contenant le buffer des particules
    Vector2 emitterPosition;
    ParticleType type;
    Rectangle zone; // Zone d'apparition pour les particules
    int emissionRate; // taux d'emision des particule
} CircularBuffer;

// Déclaration des fonctions
int init_particule(ParticleType type, float x, float y, float largeur, float hauteur, CircularBuffer * circularBuffer, int position);
int UpdateLiquideTueur_Draw(CircularBuffer * circularBuffer);
static void EmitParticle(CircularBuffer *circularBuffer);
static Particle *AddToCircularBuffer(CircularBuffer *circularBuffer);
static void UpdateParticles(CircularBuffer *circularBuffer);
static void UpdateCircularBuffer(CircularBuffer *circularBuffer);
static void DrawParticles(CircularBuffer *circularBuffer);


#endif