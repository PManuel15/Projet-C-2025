//
// Created by Manuel Pons on 14/01/2026.
//

#include "score.h"

#include <stdlib.h>
#include <unistd.h>

int ouvireFicherScore(){
    fd_score = open( CHEMIN_FICHIER , O_RDWR |O_CREAT, 0644);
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
    if (j<200) {
        tab[j]='\0';
    }
    lseek(fd_score, 0, SEEK_SET);
    free(message);
    return  tab;
}

char * getScores(){
    if (fd_score <= 0 && ouvireFicherScore() != 0) {
        return 0;
    }
    return  readFichierScore();
}

char * rajouter(char * src,  int taille, char * text, int taille_t ,int dep_t) {
    //printf("src '%s', taille %i, text '%s', taille_t %i,  dep_t %i\n",src,taille,text,taille_t,dep_t);
    char *res = malloc((size_t)taille + (size_t)taille_t + 1);
    if (!res)
        return NULL;

    for (int i = 0; i < dep_t; i++) {
        res[i] = src[i];
    }

    for (int j = 0; j < taille_t; j++) {
        res[dep_t + j] = text[j];
    }

    for (int x = dep_t; x < taille; x++) {
        res[dep_t + taille_t + (x - dep_t)] = src[x];
    }

    res[taille + taille_t] = '\0';
    return res;
}

int setScoreCourant(int score, char * nom) {
    if (strlen(nom)>10 && score > 9999) {
        return -1;
    }
    score_courant = score;
    if (fd_score <= 0 && ouvireFicherScore() != 0) {
        return -1;
    }
    char * score_fichier = readFichierScore();

    for (int i =0 ;i<10;i++)
    {
        if (score_fichier[i*16] == '\0')
        {
            char res[20];
            snprintf(res, sizeof res, "\n%-10.10s;%04u", nom, score);
            strncat(score_fichier,res, strlen(res));
            ftruncate(fd_score, 0);
            write(fd_score,score_fichier,strlen(score_fichier));
            printf("fin\n");
            break;
        }
        char sc[5];
        int x=0;
        for (int j=11;j<15;j++)
        {
            int nb = j+i*16;
            printf("score_fichier[nb] : %c\n",score_fichier[nb]);
            if (score_fichier[nb] == '0' && x != 0)
            {
                sc[x]=score_fichier[nb];
                x++;
            } else if (score_fichier[nb] != '0')
            {
                sc[x]=score_fichier[nb];
                x++;
            }

        }
        sc[x]='\0';
        int nb = atoi(sc);
        printf("nb : '%i'\n",nb);
        if (nb<score)
        {
            char res[20];
            snprintf(res, sizeof res, "%-10.10s;%04u\n", nom, score);
            char * out = rajouter(score_fichier, strlen(score_fichier), res,strlen(res),i*16);
            ftruncate(fd_score, 0);
            if (strlen(out)<=10*16+1)
            {
                write(fd_score,out,strlen(out));
            } else
            {
                write(fd_score,out,10*16-1);
            }
            break;
        }
    }
    free(score_fichier);
    return  0;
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
    //printf("%s\n",score);
    //printf("\n");
    if (setScoreCourant(88,"lol") < 0) {
        printf("erreur");
    } else
    {
        //printf("%s\n",getScores());
    }
    free(score);
}