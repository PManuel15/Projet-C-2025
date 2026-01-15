#include "raylib.h"
#include "raymath.h"
#include "piege.h"
#include "carte_vodka.h"

/*
struct Piege {
    int idpiege ; // pour identifier le piège
    // 1 == platforme mobile non mortelle
    bool actif ; // pour savoir si le 2eme joueur l'a activé
    bool termine ; // pour savoir si son activation est fini
    Rectangle zoneAffichageOriginel ; // pour memoriser la zone ou il sera initialisé
    Rectangle zoneAffichageActuelle ;
    //Rectangle zoneAffichageActuelle ; // zone ou est actuellement  le piege (== à zone originel si piege immobile)
    int blocking ; // permet de savoir sile piège à des colitions ou s'il est juste mortel au contact et ou s'il est mobile
    // 2 il est immobile et mortelle, 3 il est mobile est non mortel (des colitions normal), 4 il est mobile et mortelle
    Vector2 speed ; // vitesse du piege {(0,0} si immobile ou s'il ne fait que tomber)
    Texture2D texture ; // la texture en question
    int positionItem ; //position dans envItems
    Vector2 cheminLineaire ; //pour enregistrer un chemin linéaire {variationxmax,variationymax}
    Vector2 positionIni ;
    Rectangle rectColition ;
    Rectangle sourcePiege ;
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

int proxi(Player pl, struct Piege *p, int nbJoueur) {
    if (nbJoueur == 2){
        if ((pl.position.x >= p->zoneAffichageActuelle.x - 200) && (pl.position.x <= p->zoneAffichageActuelle.x + p->zoneAffichageActuelle.width + 200 )) {
            return 1 ;
        }
        else {
            return 0 ;
        }
    }
    else {
        if ((pl.position.x >= p->zoneAffichageActuelle.x - 60) && (pl.position.x <= p->zoneAffichageActuelle.x + p->zoneAffichageActuelle.width + 60 )) {
            return 1 ;
        }
        else {
            return 0 ;
        }
    }
}

/*
exemple de platforme tombante
{PlateformeTomb, false, false, {2784,276,512,64},{2784,276,512,64}, 3, {0,0}, platformetombante1, 40, {0,0}, origine, {2784,276,512,64}, sourceRecPlat1, NULL }

{PlateformeTomb, l'id du piege

false, s'il est actif (toujours initialiser à faux)
false,  s'il est terminer (toujours initialiser à faux)

{2784,276,512,64}, c'est le rectangle qui va dire ou est affiché (c'est pas les colitions) actuellement le piege (varie si le piege se deplace)
{2784,276,512,64}, stock l'emplacement original du piege (c'est une constante)

3(le blocking), ici on indique si le piege est juste blockant et immobile (1) lethal et immobile (2) blockant et mobile (3) lethal et mobile (4) 
{0,0}, ici c'est la vitesse du piege, comme il est inicialement immobile c'est à 0,0
platformetombante1, la texture
40,  le envitem correspondant à se piege
{0,0}, ici on stock de combien peux varier le piege en coordonner x ou y (utilisé que sur des poursuivant)
origine,  c'est le point {0,0} pour absolument tout les pieges sauf les ball  de demolition
{2784,276,512,64}, la zone de colition qui vas etre mise dans le envItem corespondant au piege (c'est la colition)
sourceRecPlat1, le restangle source de la texture
NULL }, pour le liquide tueur à prendre à part

*/
void UpdatePlatformeMobile(Player pl, struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse, int nbJoueur) {
    // Déclenche l’écroulement
    if ( (nbJoueur==2 && proxi(pl,p, nbJoueur) && touchePresse && !p->termine) || (nbJoueur==1 && proxi(pl,p, nbJoueur) && !p->termine) ) {
        p->actif = true;
    }

    // <<< Ajout : régénération au clavier
    if (IsKeyPressed(KEY_J) && p->termine ) {
        p->actif = false ;
        p->termine = false ;
        item[p->positionItem].rect  = p->rectColition ;
        p->zoneAffichageActuelle = p->zoneAffichageOriginel ;
    }

    // Chute progressive des blocs
    if (p->actif && !p->termine) {
        item[p->positionItem].rect.y += gravite*delta/3 ;
        p->zoneAffichageActuelle.y += gravite*delta/3 ;
    }

    if (item[p->positionItem].rect.y >= 1000) { // ça signifie que la platforme est bien trop basse pour etre vue par le joueur
        p->termine = true;
    }
}

/*
{Poursuivant, l'id du piege

false, s'il est actif (toujours initialiser à faux)
false,  s'il est terminer (toujours initialiser à faux)

{632,334,100,100}, c'est le rectangle qui va dire ou est affiché (c'est pas les colitions) actuellement le piege (ici il varie)
{632,334,100,100}, stock l'emplacement original du piege (c'est une constante)

4, 
{250,0}, ici c'est la vitesse du piege, il a une vitesse x de 250 et y est modifier pas la "graviter"
russian, la texture
41, 
{100,526}, 
origine, 
{642,334,85,85}, 
sourceRecRussian, 
NULL },
*/
void UpdatePoursuivant(Player pl, struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse, int nbJoueur){
    
    if ((nbJoueur==2 && proxi(pl,p, nbJoueur) && touchePresse && !p->actif) || (nbJoueur==1 && proxi(pl,p, nbJoueur) && !p->actif)){
        p->speed.y = -700 ;
        p->actif = true ;
    }

    //ici cheminLineaire y est utilisé pour dire jusqu'a qu'elle y il peut tomber (fausse colition)
        if (item[p->positionItem].rect.y >  p->cheminLineaire.y-item[p->positionItem].rect.height){
            item[p->positionItem].rect.y =  p->cheminLineaire.y-item[p->positionItem].rect.height;
            p->zoneAffichageActuelle.y =  p->cheminLineaire.y-p->zoneAffichageOriginel.height;
            p->speed.y = 0;
            p->actif = false ;
        }


    if (!p->termine) {

        item[p->positionItem].rect.x += p->speed.x * delta;
        p->zoneAffichageActuelle.x += p->speed.x * delta;

        if (item[p->positionItem].rect.y < p->cheminLineaire.y-item[p->positionItem].rect.height || p->actif) {
            p->speed.y += gravite * delta;
            item[p->positionItem].rect.y += p->speed.y * delta;
            p->zoneAffichageActuelle.y += p->speed.y * delta;
        }
        
        // Rebond sur les bords 
        if (item[p->positionItem].rect.x > p->rectColition.x + p->cheminLineaire.x) {
            p->sourcePiege.width = -p->texture.width ;
            p->speed.x *= -1;
        }

        if (item[p->positionItem].rect.x < p->rectColition.x - p->cheminLineaire.x) {
            p->sourcePiege.width = p->texture.width ;
            p->speed.x *= -1;
        }
            
    }
}


// pivot stoqué dans positionIni c'est une constante
// rayon est implicitement stoqué dans la hauteur et largeur des rectangles ( == rayon*2)
// longeur stoqué dans cheminLineaire.x
// angle stoqué dans cheminlinéaire.y
// vitesse est stoqué dans speed.x
// dans speed.y va etre stoquer le decalage de frame entre le lancement et les moments ou la ball est mobile
// la position du point mobile lier à pivot est stoqué dans zoneAffichageActuelle.x et .y
void UpdateBallDemolition(Player pl, struct Piege *p, EnvItem item[], bool touchePresse, int nbJoueur){
    
    // Déclenche le piege
    if ((nbJoueur==2 && touchePresse && !p->actif) || (nbJoueur==1 && !p->actif)) {
        p->actif = true;
        p->speed.y = GetTime() + 90;
    }

    /*
    // régénération au clavier
    if (IsKeyPressed(KEY_R) && p->termine ) {
        p->actif = false ;
        p->termine = false ;
        p->cheminLineaire.y = 0 ;
        item[p->positionItem].rect  = p->rectColition ;
        p->zoneAffichageActuelle = p->zoneAffichageOriginel ;
    }
    */

    // action du piege
    if (p->actif && !p->termine) {

        // recalcul l'angle du pivot
        p->cheminLineaire.y = sinf((GetTime()-p->speed.y) * p->speed.x) * 1.1f;

        // recalcul le centre de la bille
        p->zoneAffichageActuelle.x = p->positionIni.x + sinf(p->cheminLineaire.y) * p->cheminLineaire.x - p->zoneAffichageActuelle.width/2 ;
        p->zoneAffichageActuelle.y = p->positionIni.y + cosf(p->cheminLineaire.y) * p->cheminLineaire.x - p->zoneAffichageActuelle.width/2 ;

        item[p->positionItem].rect.x = p->positionIni.x + sinf(p->cheminLineaire.y) * p->cheminLineaire.x - item[p->positionItem].rect.width/2 ;
        item[p->positionItem].rect.y = p->positionIni.y + cosf(p->cheminLineaire.y) * p->cheminLineaire.x - item[p->positionItem].rect.width/2 ;
        
        // le draw va etre un rectange faut voir si ça fait pas des colitions trop incohérente
        // la draw de la tige se ferra surement à la mano dans le begin draw aprés le back groud pour qu'elle soit visible
    }

    /*    pas sure que ce piege se désactive
    
    //desactivation automatique
    if () {
        p->termine = true;
    }
    */
}

void UpdateLiquideTueur(Player pl,struct Piege *p, EnvItem item[], bool touchePresse, int nb_Joueur) {
    // Déclenche le piege
    if (!p->actif) {
        Rectangle r = {1000, 1000, p->rectColition.width,p->rectColition.height};
        item[p->positionItem].rect  = r;
    }
    if (((touchePresse && nb_Joueur == 2) || nb_Joueur == 1) && !p->termine && proxi(pl,p,nb_Joueur) && !p->termine) {
            p->actif = true;
            p->termine = true;
            item[p->positionItem].rect  = p->rectColition ;
            p->cheminLineaire.x = GetTime();
    }


    // régénération au clavier
    if (IsKeyPressed(KEY_R) && p->termine ) {
        p->actif = false ;
        p->termine = false ;
        Rectangle r = {1000, 1000, p->rectColition.width,p->rectColition.height};
        item[p->positionItem].rect  = r;
    }

    //desactivation automatique
    if (p->actif && GetTime()-p->cheminLineaire.x >= 10) {
        p->actif = false;
    }
}

/*

// structre bille pendule 
typedef struct Bille {
    Vector2 pivot;
    float longueur;
    float angle;
    float vitesse;
    float rayon;
} Bille;

    // collision bille 
        if (!pause && !mort) {
            bille.angle = sinf(GetTime() * bille.vitesse) * 1.1f;
            Vector2 posBille = { 
                bille.pivot.x + sinf(bille.angle) * bille.longueur, 
                bille.pivot.y + cosf(bille.angle) * bille.longueur 
            };
            // si la bille touche le rectangle du perso
            if (CheckCollisionCircleRec(posBille, bille.rayon, player.rectP)) {
                mort = true;
            }
        }

        // draw bille  
            Vector2 pb = { 
                bille.pivot.x + sinf(bille.angle) * bille.longueur, 
                bille.pivot.y + cosf(bille.angle) * bille.longueur 
            };
            DrawLineEx(bille.pivot, pb, 3.5f, DARKGRAY);
            DrawCircleV(pb, bille.rayon, MAROON);
    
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
        item[p->positionItem].rect  = p->rectColition ;
        p->zoneAffichageActuelle = p->zoneAffichageOriginel ;
    }

    // action du piege
    if (p->actif && !p->termine) {}

    //desactivation automatique
    if (x) {
        p->termine = true;
    }
*/