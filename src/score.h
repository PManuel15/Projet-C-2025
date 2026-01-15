//
// Created by Manuel Pons on 14/01/2026.
//

#ifndef SCORE
#define SCORE

#include <fcntl.h>
#include <string.h>
#include <stdio.h>

#define CHEMIN_FICHIER "./score/score.txt"
#define NOM_FICHIER "score.txt"

int score_courant = 0;
int fd_score = 0;



int ouvireFicherScore();

void * readFichierScore();

char * getScores();

int setScoreCourant(int score, char * nom);

int getScoreCourant();

#endif