//
// Created by Manuel Pons on 14/01/2026.
//

#include "score.h"

int ouvireFicherScore(){
    fd_score = open( strcat(CHEMIN_FICHIER, NOM_FICHIER) , O_RDWR, 644);
    if (fd_score == -1) {
        printf("ERREUR ouverture du ficheir score\n");
        return -1;
    }
    return 0;
};

void getScores(int * score){

};

int getScoreCourant() {
    return score_courant;
};

void addScoreCourant(int temps) {

};