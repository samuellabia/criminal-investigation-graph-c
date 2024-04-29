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
    return FRERE <=id && id<=ONCLE;
}

bool est_lien_professionel(rtype id) {
    return id==CHEF || id==COLLEGUE;
}
bool est_lien_connaissance(rtype id) { 
    ; 
}
char* toStringRelation(rtype id) { 
    return ""; 
}



