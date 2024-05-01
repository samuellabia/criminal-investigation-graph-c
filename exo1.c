// relations.c�: d�finit le point d'entr�e pour l'application .


typedef int bool;
#define false 0
#define true -1


#include "stdlib.h"
#include "memory.h"
#include "stdio.h"
#include "string.h"


////////////////////////////////////////
// Exercice 1: Classement des Relations

typedef enum {
	FRERE = 2, COUSIN, PARENT, ONCLE, EPOUX, AMI, VIT, CONNAIT,
	CHEF, COLLEGUE, LOCATAIRE, TRAVAILLE, PROPRIETAIRE, SITUE, DECOUVERT
} rtype;


bool est_lien_parente(rtype id) {
    return (FRERE <=id && id<=EPOUX);
}

bool est_lien_professionel(rtype id) {
    return (id==CHEF || id==COLLEGUE);
}

bool est_lien_connaissance(rtype id) { 
    return (id >= AMI && id <= CONNAIT);  //relations de connaissance AMI VIT CONNAIT ? 
}


char* toStringRelation(rtype id) {
    switch(id) {
        case FRERE:
            return "frère ou sœur de";
        case COUSIN:
            return "cousin/cousine";
        case PARENT:
            return "père/mère";
        case ONCLE:
            return "oncle/tante";
        case EPOUX:
            return "époux/épouse";
        case AMI:
            return "ami de";
        case VIT:
            return "vit avec";
        case CONNAIT:
            return "connait";
        case CHEF:
            return "supérieur de";
        case COLLEGUE:
            return "collègue de";
        case LOCATAIRE:
            return "locataire";
        case TRAVAILLE:
            return "travaille à";
        case PROPRIETAIRE:
            return "propriétaire";
        case SITUE:
            return "situé à";
        case DECOUVERT:
            return "découvert à";
        default:
            return "relation inconnue";
    }

}

int main(){
    printf("%s\n", est_lien_parente(ONCLE) ? "true" : "false"); //affiche bien true
    printf("%s\n", est_lien_parente(CONNAIT) ? "true" : "false"); //affiche bien false
    printf("%s\n",toStringRelation(8));
    
    return 0;
}


