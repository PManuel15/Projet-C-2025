//
// Created by Manuel Pons on 14/01/2026.
//

#include "score.h"

#include <stdlib.h>
#include <unistd.h>

int ouvireFicherScore(){
    fd_score = open( CHEMIN_FICHIER , O_RDWR, 0644);
    if (fd_score == -1) {
        printf("ERREUR ouverture du fichier score\n");
        return -1;
    }
    return 0;
};

void * readFichierScore() {
    char *message=malloc(sizeof(char)*20);
    int nb;
    int j=0;
    char * tab = malloc(sizeof(char)*20*10);

    do{
        nb =read(fd_score,message,20);
        for (int i =0;i<nb;i++){
            tab[j]=message[i];
            j++;
        }
        //recup le message est le metre dans un tableau

    }while(nb>0);
    free(message);
    return  tab;
}

char * getScores(){
    if (fd_score == 0 && ouvireFicherScore() != 0) {
        return 0;
    }
    return  readFichierScore();
}

void setScoreCourant(int score) {
    score_courant = score;
}
int getScoreCourant() {
    return score_courant;
}

int main() {
    char * score;
    score = getScores();
    if (score==0) {
        return 0;
    }
    for (int i = 0; i<10; i++) {
        for (int j = 0; j<20; j++) {
            if (score[j+i*20]!='\0') {
                printf("%c",score[j+i*20]);
            }
        }
    }
    printf("\n");
}