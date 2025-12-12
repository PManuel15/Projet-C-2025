#ifndef PIEGE
#define PIEGE

typedef struct EnvItem {
    Rectangle rect;
    int blocking;
    Color color;
} EnvItem;

struct Piege {
    int idpiege ; // pour identifier le piège
    // 1 == platforme mobile non mortelle
    bool actif ; // pour savoir si le 2eme joueur l'a activé
    bool termine ; // pour savoir si son activation est fini
    Rectangle zoneAffichageOriginel ; // pour memoriser la zone ou il sera initialisé
    //Rectangle zoneAffichageActuelle ; // zone ou est actuellement  le piege (== à zone originel si piege immobile)
    int blocking ; // permet de savoir sile piège à des colitions ou s'il est juste mortel au contact et ou s'il est mobile
    // 2 il est immobile et mortelle, 3 il est mobile est non mortel (des colitions normal), 4 il est mobile et mortelle
    int speedx ; // vitesse du piege {(0,0} si immobile ou s'il ne fait que tomber)
    bool atexture ; // permet de savoir s'il faudra draw une texture par dessus
    Texture2D texture ; // la texture en question
    int positionItem ; //position dans envItems
    Vector2 cheminLineaire ; //pour enregistrer un chemin linéaire {variationxmax,variationymax}
};

void UpdatePlatformeMobile(struct Piege *p, EnvItem item[], int gravite, float delta, bool touchePresse);

//void UpdatePoursuivant();

#endif