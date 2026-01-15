#ifndef PIEGE
#define PIEGE
#include "liquidetueurs.h"

//position pour le liquide tueur (qui tue pas forcement comment on le rend blocking mais bon c'est pas grave ;) )
#define ParticulePositionHaut 0
#define ParticulePositionBas 1
#define ParticulePositionMillieu 2

typedef struct EnvItem {
    Rectangle rect;
    int blocking;
    Color color;
} EnvItem;

typedef struct Player {
    Vector2 position;
    Texture2D texture;
    float speed;
    bool canJump;
    bool canX_R;
    bool canX_L;
    Rectangle cameraPlayerACT;
    Rectangle cameraPlayerActAnge;
    Rectangle cameraPlayer;
    Rectangle cameraPlayerUP;
    Rectangle cameraPlayerDOWN;
    Rectangle rectP;
} Player;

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
    Vector2 cheminLineaire ; //pour enregistrer un chemin linéaire {variationxmax,variationymax} (pour les aller -retour avec x)
    Vector2 positionIni ;
    Rectangle rectColition ;
    Rectangle sourcePiege ;
    CircularBuffer * liquideBuffer;
};

int proxi(Player pl, struct Piege *p, int nbJoueur);

void UpdatePlatformeMobile(Player pl, struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse, int nbJoueur);

void UpdatePoursuivant(Player pl, struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse, int nbJoueur);

void UpdateBallDemolition(Player pl, struct Piege *p, EnvItem item[], bool touchePresse, int nbJoueur);

void UpdateLiquideTueur(Player pl,struct Piege *p, EnvItem item[], bool touchePresse, int nb_Joueur);

#endif

