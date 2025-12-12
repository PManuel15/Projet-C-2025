#include "raylib.h"
#include "raymath.h"
#include "piege.h"
#include "carte_vodka.h"

/*
struct Piege { //juste pour l'auto  completion, c'est à enlever
    int idpiege ; // pour identifier le piège
    bool actif ; // pour savoir si le 2eme joueur l'a activé
    bool termine ; // pour savoir si son activation est fini
    Rectangle zoneAffichageOriginel ; // pour memoriser la zone ou il sera initialisé
    Rectangle zoneAffichageActuelle ; // zone ou est actuellement  le piege (== à zone originel si piege immobile)
    int bloking ; // permet de savoir sile piège à des colitions ou s'il est juste mortel au contact et ou s'il est mobile
    // 2 il est immobile et mortelle, 3 il est mobile est non mortel (des colitions normal), 4 il est mobile et mortelle
    int vitesse ; // vitesse du piege (0 si immobile)
    bool atexture ; // permet de savoir s'il faudra draw une texture par dessus
    Texture2D texture // la texture en question
};
*/

// Le role d'une fonction Update pour un piège est de savoir ou il doit etre maintenant
// et ou est ce qu'il peut aller, elle ne s'occupe pas de l'affichage
// les pièges n'ont pas des colitions entre eux sauf les pièges qui te suivent
// l'affichage sera surement géré au long terme par un fonction générale DrawTout()
// mais c'est pas à faire pour l'instant
// il faut penser à mettre une condition de proximité avec le joueur
// pour que tout le piege de la même categorie ne s'actif pas en même temps
// idee : R pour reset tour les piège qui peuvent etre reset pour l'instant

void UpdatePlatformeMobile(struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse) {
    // Déclenche l’écroulement
    if (touchePresse && !p->termine) {
        p->actif = true;
    }

    // <<< Ajout : régénération au clavier
    if (IsKeyPressed(KEY_R) && p->termine ) {
        p->actif = false ;
        p->termine = false ;
        item[p->positionItem].rect  = p->zoneAffichageOriginel ;
    }

    // Chute progressive des blocs
    if (p->actif && !p->termine) {
        item[p->positionItem].rect.y += gravite*delta/3 ;
    }

    if (item[p->positionItem].rect.y >= 1000) { // ça signifie que la platforme est bien trop basse pour etre vue par le joueur
        p->termine = true;
    }

void UpdatePoursuivant(struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse){
    if (IsKeyPressed(KEY_G) && !p->termine) {
             p->actif = true;  // La balle devient actif
        }

     // Mise à jour de la balle si elle est actif
    if (p->actif && !p->termine) {
        // Déplacement selon la vitesse et le temps écoulé
        item[p->positionItem].rect.x += p->speedx * deltaTime;
        item[p->positionItem].rect.y += gravite*delta/3 ;

        // Rebond  sur les bords 
        if (item[p->positionItem].rect.x > ) {
            item[p->positionItem].rect.x = p->radius;
            p->speedx.x *= -1;
        }
            
    }
}

/*
patron pour un Update piege

void Update(struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse) {
    
    // Déclenche le piege
    if (touchePresse && !p->termine) {
        p->actif = true;
    }

    // régénération au clavier
    if (IsKeyPressed(KEY_R) && p->termine ) {
        p->actif = false ;
        p->termine = false ;
        item[p->positionItem].rect  = p->zoneAffichageOriginel ;
    }

    // action du piege
    if (p->actif && !p->termine) {}

    //desactivation automatique
    if (x) {
        p->termine = true;
    }
*/
}