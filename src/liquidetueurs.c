#include "raylib.h"
#include <stdlib.h>         // pour utiliser calloc() et free()
#include <math.h>           // pour les fonctions mathématiques :  cosf(), sinf()
#include "liquidetueurs.h"

#define char particleTypeNames[4][10] = { "WATER", "SMOKE", "FIRE", "PETROLEUM"};  // tableau des exemples de particules éjéctées

//init
int init_particule(ParticleType type, float x, float y, float largeur, float hauteur, CircularBuffer * circularBuffer, int position){

    Particle *particles = (Particle*)calloc(MAX_PARTICLES, sizeof(Particle));
    if (!particles) {
        TraceLog(LOG_ERROR, "calloc failed for particles");
        return 0;
    }
    circularBuffer->head = 0;
    circularBuffer->tail = 0;
    circularBuffer->particles = particles;
	if(position == 0){
		circularBuffer->emitterPosition = (Vector2){x+(largeur/2), y };
	}
	else if(position == 1){
		circularBuffer->emitterPosition = (Vector2){x+(largeur/2), y+hauteur };
	}
	else {
		circularBuffer->emitterPosition = (Vector2){x+(largeur/2), y+(hauteur/2) };
	}
    circularBuffer->type = type;
    circularBuffer->zone = (Rectangle){x, y, largeur, hauteur};
    circularBuffer->emissionRate = 1;

	return 1;
}

int UpdateLiquideTueur_Draw(CircularBuffer * circularBuffer)
{
    // Paramètre d'émissions des particules 

    int emissionRate = circularBuffer->emissionRate;   // Négatif : une particule toutes les -X frames donc  en positif -> une particule toutes les X frames pour notre cas
    // Mise à jour et émissions de nouvelles particules :
    // si emissionRate vaut 1 -> une particule est créée à chaque frame
    // si emissionRate < 0 -> une particule est créée toutes les x images
    // si emissionRate > 0 -> on crée emissionRate+1 particules chaque frame
       
    if (emissionRate < 0)
    {
       if (rand()%(-emissionRate) == 0) EmitParticle(circularBuffer);
    }
    else
    {
       for (int i = 0; i < emissionRate; i++) EmitParticle(circularBuffer);
    }

    // Mise à jour des paramètres de chaque particule (position, vitesse, durée de vie, ...etc)
    UpdateParticles(circularBuffer);

    // Suppression des particules mortes du buffer circulaire
    UpdateCircularBuffer(circularBuffer);

    // Graphisme
    // Appel de la fonction pour dessiner toutes les particules
    DrawParticles(circularBuffer);

    return 0;
}


// Corps des fonctions déclarées plus haut 

static void EmitParticle(CircularBuffer *circularBuffer)
{
    Particle *newParticle = AddToCircularBuffer(circularBuffer);

    // Si le buffer est plein on ne créé pas de nouvelles particules 
    if (newParticle != NULL)
    {
        newParticle->position = circularBuffer->emitterPosition;
        newParticle->alive = true;
        newParticle->lifeTime = 0.0f;
        newParticle->type = circularBuffer->type;
        float speed = (float)(rand()%10)/5.0f;
        switch (circularBuffer->type)        // teste la valeur de type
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
                speed /= 2.0f;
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
        particle = &circularBuffer->particles[circularBuffer->head];
        circularBuffer->head = (circularBuffer->head + 1)%MAX_PARTICLES;
    }

    return particle;
}

static void UpdateParticles(CircularBuffer *circularBuffer)
{
    for (int i = circularBuffer->tail; i != circularBuffer->head; i = (i + 1)%MAX_PARTICLES)
    {
        // Mise à jour de la vie des particules et de leur positions 
        circularBuffer->particles[i].lifeTime += 1.0f/60.0f; // 60 FPS (image par secondes) -> 1/60 seconde par frame

        switch (circularBuffer->particles[i].type)
        {
            case WATER:
            case PETROLEUM:
            {
                circularBuffer->particles[i].position.x += circularBuffer->particles[i].velocity.x;
                circularBuffer->particles[i].velocity.y +=  (circularBuffer->particles[i].type == WATER) ? 0.2f : 0.1f; // Gravité
                circularBuffer->particles[i].position.y += circularBuffer->particles[i].velocity.y;

                if (circularBuffer->particles[i].type == PETROLEUM){
                    circularBuffer->particles[i].radius += 0.2f;
                }
                    
            } break;


            case SMOKE:
            case FIRE: 
            {
               circularBuffer->particles[i].position.x += circularBuffer->particles[i].velocity.x;

                if(circularBuffer->particles[i].type == SMOKE){
                
                    circularBuffer->particles[i].velocity.y -= 0.05f;  // Remonte
                    circularBuffer->particles[i].position.y += circularBuffer->particles[i].velocity.y;
                    circularBuffer->particles[i].radius += 0.5f;       // Fumée s'agrandit
                    circularBuffer->particles[i].color.a -= 4;         // Fumée disparaît progressivement

                    if(circularBuffer->particles[i].color.a < 4)
                        circularBuffer->particles[i].alive = false;
                   }

                if(circularBuffer->particles[i].type == FIRE){
                
                    circularBuffer->particles[i].position.x += cosf(circularBuffer->particles[i].lifeTime*215.0f);
                    circularBuffer->particles[i].velocity.y -= 0.05f;  // Remonte
                    circularBuffer->particles[i].position.y += circularBuffer->particles[i].velocity.y;
                    circularBuffer->particles[i].radius -= 0.15f;      // Le feu rétrécit
                    circularBuffer->particles[i].color.g -= 3;

                    if(circularBuffer->particles[i].radius <= 0.02f)
                        circularBuffer->particles[i].alive = false;
                }
            } break;

            default: break;
        }

        //  Désactive la particule lorsqu'elle sort de l'écran
        Vector2 center = circularBuffer->particles[i].position;
        Rectangle zone = circularBuffer->zone;

        if ((center.x < zone.x) ||
            (center.x > zone.x + zone.width) ||
            (center.y < zone.y) ||
            (center.y > zone.y + zone.height))
        {
            circularBuffer->particles[i].alive = false;
        }
    }
}

static void UpdateCircularBuffer(CircularBuffer *circularBuffer)
{
    // Parcourt le buffer circulaire et déplace le tail pour ignorer les particules qui ne sont plus actives
    while ((circularBuffer->tail != circularBuffer->head) && !circularBuffer->particles[circularBuffer->tail].alive)
    {
        circularBuffer->tail = (circularBuffer->tail + 1)%MAX_PARTICLES;
    }
}

static void DrawParticles(CircularBuffer *circularBuffer)
{
    for (int i = circularBuffer->tail; i != circularBuffer->head; i = (i + 1)%MAX_PARTICLES)
    {
        if (circularBuffer->particles[i].alive)
        {
            DrawCircleV(circularBuffer->particles[i].position,
                        circularBuffer->particles[i].radius,
                        circularBuffer->particles[i].color);
        }
    }
}