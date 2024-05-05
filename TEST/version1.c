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

////////////////////////////////////////
// Exercice 2: Liste de pointeurs

typedef struct s_node {
	void *val;  // pointeur vers objet quelconque
	struct s_node *suiv;
} *listeg;

listeg listegnouv() {
	return NULL; 
}

listeg adjtete(listeg lst, void *x)
{
	listeg tete=(listeg)calloc(1,sizeof(struct s_node));
	if (tete==NULL){
		fprintf(stderr, "Erreur d'allocation de mémoire.\n");
        exit(EXIT_FAILURE);

	}
	tete->val=x;
	tete->suiv=lst; //la tete  a été rattachée à la liste
	return tete;
}


listeg adjqueue(listeg lst, void *x)
{
	listeg queue=(listeg) calloc(1,sizeof(struct s_node));
	if (queue==NULL){
		fprintf(stderr, "Erreur d'allocation de mémoire.\n");
        exit(EXIT_FAILURE);
	}
    queue->val=x;
	if (lst == NULL) {
        return queue;  // Si la liste est vide, le nouvel élément est la liste
    }

	listeg copy=lst;
	while(lst->suiv!=NULL){
		copy=copy->suiv; //on parcourt la liste jusqu'à la fin
	}
	copy->suiv=queue; //on rattache la queue à la liste, dès qu'on arrive à la fin

	return lst;
}


listeg suptete(listeg lst)
{
	if (lst==NULL){
		return NULL;
	}
	listeg apres=lst->suiv; //NULL si lstn'a qu'un seul élément
    //free(lst->val);
	free(lst);
	return apres;
}

void *tete(listeg lst)
{
	return lst->val; //on renvoie donc la valeur de la tete ici
}

int longueur(listeg lst)
{

	int compt=0;

	while (lst !=NULL){
		compt++;
        lst=lst->suiv; //éviter une boucle while infinie
	}
    return compt;
	}

bool estvide(listeg lst)
{
	return lst==NULL;

}

void detruire(listeg lst)
{
    while(lst!=NULL){
        lst=suptete(lst);
    }

}

listeg rech(listeg lst,
 void *x, int(*comp)(void *, void *))
{
    listeg resultat=listegnouv();

    while(lst){
		//printf("Recherche : %s\n", (char*)x); debogage
        if (comp(lst->val,x)==0){
        	resultat=adjtete(resultat,lst->val);
        }
        lst=lst->suiv;
    }
    return resultat;
}

// FONCTION DE COMPARAISON POUR DEUX ENTIERS?
/*int comp(void *a, void *b) {
    return *(int*)a - *(int*)b;
}*/

/*
// TEST N1 QUI MARCHAIT
int main() {
    // Crée une nouvelle liste
    listeg lst = listegnouv();
    printf("Nouvelle liste créée.\n");

    // Teste estvide sur une liste vide
    printf("Est vide (doit être 1) : %d\n", estvide(lst));

    // Teste adjtete et adjqueue
    int a = 1, b = 2, c = 3;
    lst = adjtete(lst, &a);
    lst = adjqueue(lst, &b);
    lst = adjtete(lst, &c);
    printf("Ajouté 1 en tête, 2 en queue, et 3 en tête.\n");

    // Teste longueur
    printf("Longueur (doit être 3) : %d\n", longueur(lst));

    // Teste estvide sur une liste non vide
    printf("Est vide (doit être 0) : %d\n", estvide(lst));

    // Teste tete
    printf("Tête (doit être 3) : %d\n", *(int*)tete(lst));

    // Teste rech
    int x = 2;
    listeg res = rech(lst, (void*)&x, comp);
    if (res != NULL) {
        printf("Trouvé (doit être 2) : %d\n", *(int*)tete(res));
    } else {
        printf("Non trouvé\n");
    }

    // Teste suptete
    lst = suptete(lst);
    printf("Tête après suppression (doit être 1) : %d\n", *(int*)tete(lst));

    // Libère la mémoire
    detruire(lst);
    detruire(res);

    printf("Tous les tests ont réussi.\n"); 

    return 0;
}*/

//EXO3



// Exercice 3: Construction du graphe

#define LONG_NOM_MAX 64

typedef enum { PERSONNE=1, OBJET, ADRESSE, VILLE } etype;
typedef struct s_entite {
	//d'ou tableau e 64 caractères
	char nom[LONG_NOM_MAX]; // le nom de l�entit� p.ex � Peugeot 106 � 
	etype ident; // l�identifiant associ�, p.ex OBJET
} *Entite;
//3.1 les structures de donn�es

typedef struct s_sommet { 
    listeg larcs; //liste d'arcs qui le concernent (selon mon entendement)
    Entite x; //expression de l'entité du sommet en question
} *Sommet;

typedef struct s_arc {
    rtype t; //lien 
    Entite x; //pointeur vers struct s_entite
} *Arc;

typedef struct s_relations {
    listeg lnoeuds;
}*Relations;


//3.2 les constructeurs
Entite creerEntite(char *s, etype e)
{
	Entite nouv=(Entite)calloc(1,sizeof(struct s_entite) ); //
	if (nouv==NULL){
		fprintf(stderr,"erreur lors de la création de la nouvelle entité");
		return NULL;
	}

	nouv->ident=e;
	strcpy(nouv->nom,s);//
	//nouv->nom[LONG_NOM_MAX]='\0'; //on le termine avec le caractère de fin de chaine
	return nouv;
}


Sommet nouvSommet(Entite e)
{
	//on crée un espace mémoire pour ce faire
	Sommet s = (Sommet)calloc(1,sizeof(struct s_sommet));
    if (!s) {
        fprintf(stderr, "Erreur d'allocation mémoire pour Sommet\n");
        return NULL;
    }
	//s->larcs=NULL; on initialise ses pointeurs à NULL
	s->x=e;
	return s;
}

Arc nouvArc(Entite e, rtype type) //un arc est toujours rattaché à un sommeyt , ici c'est plutot l'entité qui se greffe en queslque sorte au sommet quui a déjà une entité quoi
{
	//on crée juste la boite qui contient l'arc
	Arc a= (Arc)calloc(1,sizeof(struct s_arc));
	if (!a) {
        fprintf(stderr, "Erreur d'allocation mémoire pour Arc\n");
        return NULL;
    }
    a->t = type;
    a->x = e;
	return a;
}

void relationInit(Relations *g)
    {
        *g=(Relations)calloc(1,sizeof(struct s_relations));

        if (!*g) {
            fprintf(stderr, "Erreur d'allocation mémoire pour la relation\n");
            exit(EXIT_FAILURE);
        }
}


void relationFree(Relations *g){

    listeg noeudCourant = (*g)->lnoeuds; //liste de noueuds
    while (noeudCourant != NULL) { //on parcourt les noeuds
        Sommet sommet = (Sommet)noeudCourant->val;
        listeg arcCourant = sommet->larcs;
        while (arcCourant != NULL) {
            Arc arc = (Arc)arcCourant->val;
            arcCourant = suptete(arcCourant);
            free(arc);
        }
		free(sommet->x); //on libère la mémoire de l'entité du sommet aussi
        free(sommet);
        noeudCourant = suptete(noeudCourant); //on supprim
    }
    free(*g);
    *g = NULL;
}

//3.3 les comparaisons
//aux 
int compEntiteType(void *e, void *type){
    if (e==NULL){
		fprintf(stderr,"Erreur : Pointeur e est nul.\n");
		return -1;

	}
	if (((Entite)e)->nom==NULL){
		fprintf(stderr,"Erreur : Pointeur (Entite)e->nom est nul.\n");
		return -1;

	}
	if (type==NULL){
		fprintf(stderr, "Erreur : Pointeur string est NULL.\n");
        exit(EXIT_FAILURE);
	}

    etype identite = ((Entite)e)->ident; 
    //o si on a tout bon
    return  !(identite==(etype)type); //o quand ils sont


}
int compEntite(void *e, void *string)
{

	if (e==NULL){
		fprintf(stderr,"Erreur : Pointeur e est nul.\n");
		return -1;

	}
	if (((Entite)e)->nom==NULL){
		fprintf(stderr,"Erreur : Pointeur (Entite)e->nom est nul.\n");
		return -1;

	}
	if (string==NULL){
		fprintf(stderr, "Erreur : Pointeur string est NULL.\n");
        exit(EXIT_FAILURE);
	}

	char* chaine = ((Entite)e)->nom;
    return strcmp(chaine, (char*)string);
}


int compSommet(void *s, void *string)
{
    if (s == NULL) {
        fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return -1;
    }

    if (((Sommet)s)->x == NULL) {
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return -1;
        
    }

    if (((Sommet)s)->x->nom == NULL) {
        fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return -1;
    }

    char chaine[LONG_NOM_MAX];
	strcpy(chaine,(((Sommet)s)->x)->nom);
    return strcmp(chaine, (char*)string);
}

int compArc(void *a, void *string)
{
	if (a == NULL) {
        fprintf(stderr,"Erreur : Pointeur  a est nul.\n");
		return -1;
    }
    if (((Arc)a)->x== NULL || (((Arc)a)->x)->nom == NULL) {
        //cas où les pointeurs dans la structure Arc sont nuls
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		return -1;
    }

	if (string==NULL){
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		return -1;

	}
	char chaine[LONG_NOM_MAX];
	strcpy(chaine,((Arc)a)->x->nom);
	return strcmp(chaine,(char*)string);
}

//3.4 ajout d'entites et de relations
void adjEntite(Relations g, char *nom, etype t)
{

	if (g!=NULL){
		
		listeg trouve=listegnouv();
		//rechercher cet élement
		trouve=rech(g->lnoeuds,(void*)nom,compSommet); //on recherche l'élément dans la liste de sommets

		if (!trouve){
			Entite e=creerEntite(nom,t); //o crée l'entité;
			//on crée le sommet
			Sommet s=nouvSommet(e); //l'entité est rattachée au sommet
			g->lnoeuds=adjtete(g->lnoeuds,(void*)s);
		}
		else{
			fprintf(stderr, "L'entité %s existe déjà dans le graphe.\n", nom);
			return ; //si trouvé , on ne fait rien
		}

	}
}

// PRE CONDITION: id doit �tre coh�rent avec les types des sommets correspondants � x et y
//                p.ex si x est de type OBJET, id ne peut pas etre une relation de parente
// PRE CONDITION: strcmp(nom1,nom2)!=0


void adjRelation(Relations g, char *nom1, char *nom2, rtype id)
{
    // Recherche des entités
    listeg trouve1 = rech(g->lnoeuds, (void*) nom1, compSommet);
    listeg trouve2 = rech(g->lnoeuds, (void*) nom2, compSommet);

    // Si l'une des entités n'existe pas, on ne fait rien car les entités sont censées exister au moins
    if(trouve1 == NULL || trouve2 == NULL){
        return;
    }

    // Si les deux entités existent, on vérifie s'ils sont déjà liés par un arc
    Sommet sommet1 = (Sommet)trouve1->val;
    listeg arcsommet1 = sommet1->larcs;


	Sommet sommet2=(Sommet)trouve2->val;
	listeg arcsommet2 = sommet2->larcs;


	//on recherche chacune des entités dansn l'autre

	//listeg trouveNom1dansNom2=rech(sommet2->larcs,)




    while(arcsommet1 != NULL){ //on parcourt la liste d'arcs de sommet1
        Arc arcNom1 = (Arc)arcsommet1->val;
        if(strcmp(arcNom1->x->nom,nom2)==0){ //si son nom est égal au 
            // Si un arc existe déjà, on met à jour le type de la relation
            arcNom1->t = id;
            return;
        }
        arcsommet1 = arcsommet1->suiv;
    }

    // Si aucun arc n'existe, on en crée un nouveau , on veille à le créer dans les deux sens!
    Arc newArcsommet1 = nouvArc(sommet2->x, id);
    sommet1->larcs = adjtete(sommet1->larcs, newArcsommet1);


	while(arcsommet2 != NULL){
        Arc arcNom2 = (Arc)arcsommet2->val;
        if(strcmp(arcNom2->x->nom,nom1)==0){
            // Si un arc existe déjà, on met à jour le type de la relation
            arcNom2->t = id;
            return;
        }
        arcsommet2 = arcsommet2->suiv; //on passe au suivant dans la liste d'arc
    }

    // Si aucun arc n'existe, on en crée un nouveau
    Arc newArcsommet2 = nouvArc(sommet1->x, id);
    sommet2->larcs = adjtete(sommet2->larcs, newArcsommet2);
}





/*
int main()
{
	int i;
	Relations r; relationInit(&r);
	// ajouter les entites de l'exemple
	char *tabe[] = {"KARL","LUDOVIC","CELINE","CHLOE","GILDAS","CEDRIC","SEVERINE",
		"PEUGEOT 106" ,"1, RUE DE LA RUE","STRASBOURG" };
	for (i = 0; i < 7; i++) adjEntite(r, tabe[i], PERSONNE);
	adjEntite(r, tabe[7], OBJET);
	adjEntite(r, tabe[8], ADRESSE);
	adjEntite(r, tabe[9], VILLE);

	// ajouter les relations de l'exemple
	adjRelation(r, tabe[0], tabe[1], FRERE);
	adjRelation(r, tabe[0], tabe[2], AMI);
	adjRelation(r, tabe[0], tabe[3], CONNAIT);
	adjRelation(r, tabe[0], tabe[5], COUSIN);
	adjRelation(r, tabe[0], tabe[7], PROPRIETAIRE);
	adjRelation(r, tabe[0], tabe[8], PROPRIETAIRE);
	adjRelation(r, tabe[3], tabe[4], VIT);
	adjRelation(r, tabe[5], tabe[6], EPOUX);
	adjRelation(r, tabe[5], tabe[8], LOCATAIRE);
	adjRelation(r, tabe[7], tabe[8], DECOUVERT);
	adjRelation(r, tabe[8], tabe[9], SITUE);

	relationFree(&r);
}
*/

////////////////////////////////////////
// Exercice 4: Explorer les relations entre personnes

//aux
Sommet trouveOuNULLSommet(Relations g, char* x) {
    if (g == NULL || g->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide\n");
        return NULL;
    }
    listeg trouve = rech(g->lnoeuds, (void*)x, compSommet);
	if (trouve==NULL){
		fprintf(stderr,"Le sommet %s ne fait pas partie du graphe\n",x);
		return NULL;
	}
	else{
		return (Sommet)trouve->val;

	}
}


Arc trouveOuNULLArc(Relations g,char* x, char*y){
	if (g == NULL || g->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide\n");
        return NULL;
    }

	Sommet sommetX=trouveOuNULLSommet(g,x); //on trouve le sommet auquel y est rattcahé

    listeg trouveY = rech(sommetX->larcs, (void*)y, compArc);
	if (trouveY==NULL){
		fprintf(stderr,"y n'est pas un arc de x");
		return NULL;
	}

	return (Arc)trouveY->val;
}
/*Sommet trouveSommet(Relations g, char *x,int(*comp)(void*,void*)){
	if (g == NULL || g->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide\n");
        return NULL;
    }
    struct s_node* trouve = rech(g->lnoeuds, (void*)x, comp);
	//soit rech a un probleme soit compEntite
	if (trouve==NULL){
		printf("Le sommet ne fait pas partie du graphe\n");
		return NULL;
	}
	else{
		return (Sommet)trouve->val;

	}
}*/

// 4.1 listes de relations
listeg en_relation(Relations g, char *x)
{
	if(g==NULL){
		return NULL;
	}
	//caster x en void
	//struct s_node* sommetTrouve=listegnouv();
	Sommet sommetX=trouveOuNULLSommet(g,x);//on cherche x dans la liste il n
	if (sommetX==NULL){
		fprintf(stderr,"pas de sommet ayant comme nom %s dans ce graphe\n",x);
		return NULL;
	}

	// Retourner la liste des arêtes (relations) associées à l'entité x
	return sommetX->larcs;
}

//auxiliaire
bool existeRelation(Relations g,char* x,char* y){

	Sommet sommetX=trouveOuNULLSommet(g,x); //on cherche x et y 
	Sommet sommetY=trouveOuNULLSommet(g,y);

	if (sommetX==NULL || sommetY==NULL){
		fprintf(stderr,"Relation entre les éléments %s  et %s non existants dans le graphe? Sérieusement ?\n",x,y);
		return false;

	}
	//sommetX->larcs->val; //arc
	listeg xdansY=rech(sommetY->larcs,(void*)x,compArc);
	if (xdansY == NULL) {
        fprintf(stderr,"L'entité %s n'est pas trouvée dans un arc de %s.\n", x, y);
        return false;
    }

	listeg ydansX=rech(sommetX->larcs,(void*)y,compArc);
	if (ydansX == NULL){
        fprintf(stderr,"L'entité %s n'est pas trouvée dans un arc de %s.\n", y, x);
        return false;
    }

	return true;
}

//auxiliaire



/*
bool existesommet(Relations g,char* x){
	if (g==NULL || g->lnoeuds==NULL){ //le cas fatal
		fprintf(stderr,"Le graphe est vide");
		return NULL;
	}
	struct s_node* trouve=rech(g->lnoeuds,(void*)x,compSommet);
	return trouve;

}

Sommet trouveSommet(Relations g, char* x){
	if (existesommet(g,x)){


	}
	else{
		fprintf(stderr,"Le sommet n'existe pas");
		return NULL;
	}
}
*/


listeg chemin2(Relations g, char *x, char *y)
{
	if (g==NULL || g->lnoeuds==NULL){
		fprintf(stderr,"Le graphe est vide");
		return NULL;
		
	}
	listeg resultat=listegnouv(); //contiendra les entités z ayant une relation avec x et y
	//trouver x et y
	Sommet sommetX=trouveOuNULLSommet(g,x);
	Sommet sommetY=trouveOuNULLSommet(g,y);

	if (sommetX==NULL ||sommetY==NULL){ //si l'un de deux ou ensemble
		fprintf(stderr,"Les entités n'existent pas");
		return NULL;
		
	}
    else if  (!existeRelation(g,x,y)){
        fprintf(stderr,"Erreur: Les entités ne sont pas en relation");
    }
	//on parcourt le sommets sans modifier la ref originale
	struct s_node* nodeCourant=g->lnoeuds;
	while(nodeCourant!=NULL){
		//on ajoute les entités et entités avec val
		Sommet sommetZ=(Sommet)nodeCourant->val;
		Entite entiteZ=sommetZ->x;

		if (entiteZ==NULL){
			fprintf(stderr,"Erreur dinitialisation de l'entité");
			return NULL;
		}
		//on vérifie que l'entité est bien!= de x et de y

		if (strcmp(entiteZ->nom,x)!=0 && strcmp(entiteZ->nom,y)!=0){ //z différent de x et de y
			if(existeRelation(g,x,entiteZ->nom) && existeRelation(g,y,entiteZ->nom)){
				resultat=adjtete(resultat,(void*)entiteZ);

			}
		}
		//on passe au noeud suivant
		nodeCourant=nodeCourant->suiv;
	}
	return resultat; //on renvoie la liste des entités
}

// 4.2 verifier un lien de parente
// PRE CONDITION: strcmp(x,y)!=0

//auxiliaire 
bool est_personne(Relations g,char *x){

    Sommet sommetX=trouveOuNULLSommet(g,x);
    return (sommetX->x->ident==PERSONNE);
}


bool ont_lien_parente(Relations g, char *x, char *y)
{

	if(existeRelation(g,x,y)){
		//Sommet sommetX=trouveOuNULLSommet(g,x);
		Arc arcY=trouveOuNULLArc(g,x,y);

        if(!est_personne(g,x)|| !est_personne(g,y)){
            return false;
        }
		return est_lien_parente(arcY->t);
	}
    //s'il n' ya pas de relation entre x et y
	return false;
}

//auxiliare
bool ont_lien_professionnel(Relations g, char *x,char *y){
    if(existeRelation(g,x,y)){
		//on trouve x et y 
		//Sommet sommetX=trouveOuNULLSommet(g,x);
		Arc arcY=trouveOuNULLArc(g,x,y);
        if(!est_personne(g,x)|| !est_personne(g,y)){
            return false;
        }
		return est_lien_professionel(arcY->t);
	}
	return false;
}


bool ont_lien_connaissance(Relations g, char* x, char* y){
    Arc arcY=trouveOuNULLArc(g,x,y);
    return (est_personne(g,x) && est_personne(g,y) && est_lien_connaissance(arcY->t));

    /*if(existeRelation(g,x,y)){
		//on trouve x et y 
		//Sommet sommetX=trouveOuNULLSommet(g,x);
		Arc arcY=trouveOuNULLArc(g,x,y);
        if(!est_personne(g,x)|| !est_personne(g,y)){
            return false;
        }
		return est_lien_connaissance(arcY->t);
	}
	return false;*/
}
//auxiliaire 


// 4.3 tester connaissances
// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0

bool se_connaissent(Relations g, char *x, char *y){
	//bool avere=false;
	if(existeRelation(g,x,y)){
		//on trouve x et y 
		//Sommet sommetX=trouveOuNULLSommet(g,x);
		Arc arcY=trouveOuNULLArc(g,x,y);
		return (est_lien_connaissance(arcY->t) || est_lien_parente(arcY->t) || est_lien_professionel(arcY->t));
	}
	else{
		Sommet sommetX=trouveOuNULLSommet(g,x);
		Sommet sommetY=trouveOuNULLSommet(g,y);
		//char* commun,conX,conY;
		char conX[LONG_NOM_MAX]="";
		listeg arcCourantX=sommetX->larcs;

		while(arcCourantX!=NULL && sommetY->larcs!=NULL){
			Arc arcconX=(Arc)(sommetX->larcs)->val;
			strcpy(conX,arcconX->x->nom); //on garde le nom des  connaissances de X

			if (ont_lien_parente(g,x,conX)){
				//on vérifie que c'est le cas pour y
				Arc arcY=trouveOuNULLArc(g,y,conX); //on cherche l'élément dans la liste
				if (arcY==NULL || !est_lien_parente(arcY->t)){

					arcCourantX=arcCourantX->suiv; //Si ce n'est pas une connaissance ou encore une connaissance masi pas parentée à Y  commune alors on passe au suivant
					
				}
				else{
					//s'il a eté trouvé dans y,
					return est_lien_parente(arcY->t);
				}
			}


		}
		return false;
	}
}

// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0

bool se_connaissent_proba(Relations g, char *x, char *y)
{
    bool connaissent_proba=false;

    if (g==NULL){
        fprintf(stderr,"graphe indexistant");
    }
    /*if (!est_personne(g,x) || !est_personne(g,y)){
        return false;  //si x et y ne sont pas des personnes, on ne va pas plus loin
    }*/
    /*On suppose que x et y se connaissent très probablement s’ils ont au moins une connaissance z
commune (qui est une personne), mais pas de connaisse directe et que l’une des deux connaissances au
moins est une relation de parenté, mais pas les deux à la fois (ou exclusif).*/

    /*if (se_connaissent(g,x,y)){ //si x et y se connaissent 
        return false;
    }*/


    /*if ((ont_lien_parente(g,x,y) || ont_lien_connaissance(g,x,y) || ont_lien_professionnel(g,x,y))){
        return !(se_connaissent(g,x,y));  //car se connaissen a une étdendue plus grande que ont_lien_pro..union.
    }*/

    if (se_connaissent(g,x,y)){
        return !(se_connaissent(g,x,y));
    }

    else{
        //ils ont surement une connaissance commune
        //listes de relations de x et de y
        listeg communs=chemin2(g,x,y); //liste d'entités donc communes de X et de Y
        //listeg personnes;
        if (communs==NULL){
            fprintf(stderr,"Aucune relation commune");
            //return false;
        }

        //on ne doit garder que les personnes,

        listeg tmpCommuns=communs;
        while(tmpCommuns!=NULL){ //si l'entite est une personne
            Entite courante=(Entite)tmpCommuns->val;
            if (courante->ident==PERSONNE){
                //au moins une personne donc  un return dès que l'on trouve cette personne
                if ((ont_lien_parente(g,courante->nom,x) && !ont_lien_parente(g,courante->nom,y)) || (ont_lien_parente(g,courante->nom,y) && !ont_lien_parente(g,courante->nom,x))){
                return true; //on sort de la boucle, le programme 
            }
            tmpCommuns=tmpCommuns->suiv;
        }

        return connaissent_proba;

        //listeg personnes=rech(communs,(void*)PERSONNE,compEntiteType);
        /*if (personnes==NULL){
            fprintf(stderr, "Aucune ralation commune avec des personnes");
            //return false;
        }*/

        //parcourons la liste des communs
        //si on trouve déja un lien de parenté d'une part et non d'une autre part on est bon
        
        /*listeg tmp=;
        while(tmp!=NULL){
            //on ne peut pas directement faire un return mais on va tester 
            if (
            tmp=tmp->suiv;

        }*/

        //z est en relation avec x 
        //z en relation avec Y et que l'un des deux est un lien de parenté et pas en meme temps

        //liste des relations à parcourir


       /*listeg relationsX=en_relation(g,x); //faire un free à la fin
        listeg relationsY=en_relation(g,y);
        //on parcourt un élément de la liste de X et on regarde s'il appartient à Y aussi


        //tamponn pour le parours des listes
        listeg tmpX=relationsX;
        listeg tmpY=relationsY;

        //rzltions de Z avec x  ou avecY
        rtype relationavecX,relationavecY;

        listeg trouveDansY=NULL;
        listeg trouveDansX=NULL;

        while(tmpX!=NULL){
            //nodeArcCourantX=relationsX->val; //nodeCourant est un pointeur sur
            Arc arcCourantX=trouveOuNULLArc(g,x,)
            char *nomarcCourantX=
            //on recherche dans Y
            trouveDansY=rech(relationsY,nodeArcCourantX,compArc); //ne doit contenir que des personnes
            if (!est_personne(g,nomarcCourantX) || trouveDansY==NULL){
                tmpX=tmpX->suiv;
            }
            //àa chaque fois que l'on parcourt, si ce n'est pas une personne ou que le sommet n'aapartient pas à Y alors on passe au suivant
        }*/

        //while(tmpY!NULL){

        //}
    }
}
return connaissent_proba;
}


// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0

bool se_connaissent_peutetre(Relations g, char *x, char *y){

    if( g==NULL){
        fprintf(stderr,"Le graphe est vide");
    }

    /*if (se_connaissent_proba(g,x,y)){ //s'ils se connaissent probablement alors c'est faux
        return !se_connaissent_proba(g,x,y);
        }

    //if (se_connaissent(g,x,y)){ //s'ils se connaissent alors faux
        return !se_connaissent(g,x,y);
    }*/

    if (se_connaissent(g,x,y) || se_connaissent_proba(g,x,y)){
        return false;
    }

    else{
        listeg communs=chemin2(g,x,y);
        if (communs==NULL){
            fprintf(stderr,"Aucune relation commune");
            return false;
        }
        else{
            return true;
        }
        /*listeg tmpCommuns=communs;
        while(tmpCommuns!=NULL){ //si l'entite est une personne
            Entite courante=(Entite)tmpCommuns->val;
            if (courante->ident==PERSONNE){
                //au moins une personne donc  un return dès que l'on trouve cette personne
                if ((ont_lien_parente(g,courante->nom,x) && !ont_lien_parente(g,courante->nom,y)) || (ont_lien_parente(g,courante->nom,y) && !ont_lien_parente(g,courante->nom,x))){
                return true; //on sort de la boucle, le programme 
            }
            tmpCommuns=tmpCommuns->suiv;
        }*/
    }
}

    /*listeg communs=chemin2(g,x,y);
    listeg tmp=communs;

    while(tmp!=NULL){
        //


    //au moins une connaissance commune et pas de connaissance directe
    tmp=tmp->suiv;
    }
	return false;
}*/



/* test qui n'a pas marché car j'ai essayé compareArc avec des types différents du nom sinon tut va bien"
int main() {
    // Initialisation du graphe
    Relations r;
    relationInit(&r);

    // Ajout des entités
    adjEntite(r, "Alice", PERSONNE);
    adjEntite(r, "Bob", PERSONNE);
    adjEntite(r, "Paris", VILLE);

    // Ajout des relations
    adjRelation(r, "Alice", "Bob", AMI);
    adjRelation(r, "Alice", "Paris", VIT);
    adjRelation(r, "Bob", "Paris", SITUE);

    // Test de recherche d'arcs avec un type spécifique
    printf("Recherche des relations de type AMI :\n");
    listeg resultat = rech(r->lnoeuds, (void*)AMI, compArc); //tous les arcsayant la relation ami
    while (resultat != NULL) {
        Arc arc = (Arc)resultat->val;
        printf("Relation trouvée: Type %d, Entité: %s\n", arc->t, arc->x->nom);
        resultat = resultat->suiv;
    }

    // Libération de la mémoire
    relationFree(&r);

    return 0;
}*/


////////////////////////////////////////
// Exercice 5: Affichages


//afficheEntite affiche le nom et le type, sous la forme : nom :type, par ex. KARL :personne
//afficheArc affiche sous la forme : -- rtype--> nom :type, par ex. --connait-->CHLOE:personne

void affichelg(listeg l, void(*aff)(void *))
{
    if (l==NULL){
        fprintf(stderr,"Affichage d'une liste nulle?");
        return;
    }
    listeg tmp=l;
   while(tmp!=NULL){
        aff(l->val);
        tmp=tmp->suiv;
   }
}

void afficheEntite(void *x)
{
    //afficheEntite affiche le nom et le type, sous la forme : nom :type, par ex. KARL :personne
    if(x==NULL){
        fprintf(stderr,"Ne peut pas afficher une entité nulle");
    }
    //caster x en entité
    Entite entite=(Entite)x;
    int typeMin=entite->ident;

    //pour accréder à la relation il faudra caster l'entié en arc
    //Arc associe=(Arc)entite;
    //char* relMin=islower(associe->t);
    printf("  %s :%d\n",entite->nom,typeMin);

}
void afficheArc(void *x)
{   
    if(x==NULL){
        fprintf(stderr,"Ne peut pas afficher un arc nul");
    }
    //caster en arc
    Arc arc=(Arc)x;
    Entite associe=(Entite)arc;

    //afficheArc affiche sous la forme : -- rtype--> nom :type, par ex. --connait-->CHLOE:personne
    printf("--%d-->",arc->t);
    afficheEntite((void*)associe);
}


/*void afficherEntites(Relations g) {
    if (g == NULL || g->lnoeuds == NULL) {
        printf("Le graphe est vide.\n");
        return;
    }

    printf("Entités présentes dans le graphe :\n");
    struct s_node* noeud = g->lnoeuds;
    while (noeud != NULL) {
        Sommet sommet = (Sommet)noeud->val;
        printf("- %s\n", sommet->x->nom);
        noeud = noeud->suiv;
    }
}*/


////////////////////////////////////////
// Exercice 6: Parcours

listeg rech_str(listeg lst,void* x,int(*cmp)(const char*,const char*)){ //rechercher un void dans ma listedejaVU avec ma file pour le parcours du graphe
	listeg resultat=listegnouv();
	listeg tmp=lst;
    while(tmp){
		//printf("Recherche : %s\n", (char*)x); debogage
        if (cmp((const char*)tmp->val,(const char*)x)==0){
        	resultat=adjtete(resultat,(tmp->val));
        }
        tmp=tmp->suiv;
    }
    return resultat;
}

int est_present(listeg lst, void* x, int(*cmp)(const char*, const char*)) {
    listeg tmp = lst;
    while (tmp) {
        if (cmp((const char*)tmp->val, (const char*)x) == 0) {
            return 1;
        }
        tmp = tmp->suiv;
    }
    return 0;
}

void affiche_degre_relations(Relations r, char *x) {
	if (r==NULL){
		fprintf(stderr,"Le graphe est vide");
		return ;
	}
	//on vérifie si x apparient au sommet ou pas 
    Sommet sommetX = trouveOuNULLSommet(r, x);
    if (sommetX == NULL) {
        fprintf(stderr, "%s n'appartient pas au graphe", x);
		return ;
    }

    printf("%s\n", x); //On affiche l'élément de base de notre parcours

	//initialisation de la file et de la liste 
    listeg dejAffiche = listegnouv();
    listeg file = listegnouv();

    file = adjqueue(file, (void*)x);
    dejAffiche = adjqueue(dejAffiche, (void*)x);

    int degre = 1;
	//int nbitérationsafficher=0;
    while (!estvide(file)) {

		printf("-- %d\n", degre);
		
        listeg relations = en_relation(r, (char*)file->val); //on examine ses relations de chaque tete de file
		//on commence ainsi par x

		file=suptete(file); //on le supprime après avoir cherché ses relations
		
		
		
        for (listeg tmp = relations; tmp != NULL; tmp = tmp->suiv) {
			///file = suptete(file); //on supprime chacun de ces éléments qu'on visite dans la file
            Arc relationcourante = (Arc)tmp->val;
            char *nomRelation = relationcourante->x->nom;

			

            if (!est_present(dejAffiche, (void*)nomRelation, strcmp)) {
				printf(" %s\n", nomRelation); //on affiche les relations à chaque niveau ici x
                
                file = adjqueue(file, (void*)nomRelation);//on n'ajoutera plus rien
                dejAffiche = adjqueue(dejAffiche, (void*)nomRelation); //on ajoutera
            }
        }
		degre++;
    }
	
}







//TEST DU PROFESSEUR

int main()
{
	int i,j;
	Relations r; relationInit(&r);
	// ajouter les entites de l'exemple
	char *tabe[] = {"KARL","LUDOVIC","CELINE","CHLOE","GILDAS","CEDRIC","SEVERINE",
		"PEUGEOT 106" ,"1, RUE DE LA RUE","STRASBOURG" };
	for (i = 0; i < 7; i++) adjEntite(r, tabe[i], PERSONNE);
	adjEntite(r, tabe[7], OBJET);
	adjEntite(r, tabe[8], ADRESSE);
	adjEntite(r, tabe[9], VILLE);

	// ajouter les relations de l'exemple
	adjRelation(r, tabe[0], tabe[1], FRERE); //donc on crée d'abord les entités avant les relations quoi 
	adjRelation(r, tabe[0], tabe[2], AMI);
	adjRelation(r, tabe[0], tabe[3], CONNAIT);
	adjRelation(r, tabe[0], tabe[5], COUSIN);
	adjRelation(r, tabe[0], tabe[7], PROPRIETAIRE);
	adjRelation(r, tabe[0], tabe[8], PROPRIETAIRE);
	adjRelation(r, tabe[3], tabe[4], VIT);
	adjRelation(r, tabe[5], tabe[6], EPOUX);
	adjRelation(r, tabe[5], tabe[8], LOCATAIRE);
	adjRelation(r, tabe[7], tabe[8], DECOUVERT);
	adjRelation(r, tabe[8], tabe[9], SITUE);

	// explorer les relations
	printf("%s est en relation avec:\n", tabe[0]);
	affichelg(en_relation(r, tabe[0]),afficheArc);
	printf("\n");

	for (i = 0; i < 7; i++) for (j = i + 1; j < 10; j++)
	{
		printf("<%s> et <%s> ont les relations communes:\n", tabe[i], tabe[j]);
		listeg ch = chemin2(r, tabe[i], tabe[j]);
		affichelg(ch, afficheEntite);
		printf("\n");
		detruire(ch);
	}
	printf("\n\n");

	for (i = 0; i < 10; i++) for (j = i + 1; j < 10; j++)
	{
		printf("<%s> et <%s> ont lien de parente: %s\n",
			tabe[i], tabe[j], ont_lien_parente(r, tabe[i], tabe[j]) ? "vrai" : "faux");
	}
	printf("\n");
	for (i = 0; i < 7; i++)
	{
		for (j = i + 1; j < 7; j++)
		{
			printf("<%s> et <%s> se connaissent: %s\n",
				tabe[i], tabe[j], se_connaissent(r, tabe[i], tabe[j]) ? "vrai" : "faux");
			printf("<%s> et <%s> se connaissent tres probablement: %s\n",
				tabe[i], tabe[j], se_connaissent_proba(r, tabe[i], tabe[j]) ? "vrai" : "faux");
			printf("<%s> et <%s> se connaissent peut etre: %s\n",
				tabe[i], tabe[j], se_connaissent_peutetre(r, tabe[i], tabe[j]) ? "vrai" : "faux");
		}
		printf("\n");
	}

    //affiche_degre_relations(r, tabe[3]);

	relationFree(&r);

	printf("\nPRESS RETURN\n");
	char buff[64]; fscanf(stdin, "%s", buff);
    return 0;



}



/*TEST REUSSI
int main() {
    // Initialisation du graphe
    Relations r;
    relationInit(&r);

    // Ajout des entités
    adjEntite(r, "Alice", PERSONNE);
    adjEntite(r, "Bob", PERSONNE);
	//adjEntite(r, "Alice", PERSONNE);
    adjEntite(r, "Paris", VILLE);

    // Ajout des relations
    adjRelation(r, "Alice", "Bob", AMI);
    adjRelation(r, "Alice", "Paris", VIT);
    adjRelation(r, "Bob", "Paris", SITUE);

	afficherEntites(r);

    // Recherche des entités en relation avec "Alice"
    printf("Entités en relation avec Alice :\n");
    listeg resultatsAlice = en_relation(r, "Alice");
    while (resultatsAlice != NULL) {
        Arc arc = (Arc)resultatsAlice->val;
        printf("Entité trouvée: Type de relation %d, Entité: %s\n", arc->t, arc->x->nom);
        resultatsAlice = resultatsAlice->suiv;
    }
	//test de existeRelation
	if (existeRelation(r,"Alice","Bob")){
		printf("%s et %s sont bien en relation","Alice","Bob");
	}
	else{
		printf("Aucune relation entre Alice et Bob");
	}

    // Vérification de l'existence d'une relation entre "Alice" et "Bob"
    printf("\nVérification de la relation entre Alice et Bob :\n");
    if (ont_lien_parente(r, "Alice", "Bob")) {
        printf("Il existe une relation de parenté entre Alice et Bob.\n");
    } else {
        printf("Il n'existe pas de relation de parenté entre Alice et Bob.\n");
    }

    // Recherche des chemins entre "Alice" et "Paris" via des entités
    printf("\nChemins entre Alice et Paris :\n");
    listeg chemins = chemin2(r, "Alice", "Paris");
    while (chemins != NULL) {
        Entite entite = (Entite)chemins->val;
        printf("Chemin trouvé: Entité: %s\n", entite->nom);
        chemins = chemins->suiv;
    }

	// Test de la connaissance entre "Alice" et "Paris"
    printf("Vérification de la connaissance entre Alice et Paris :\n");
    if (se_connaissent(r, "Alice", "Paris")) {
        printf("Alice et Paris se connaissent.\n");
    } else {
        printf("Alice et Paris ne se connaissent pas.\n");
    }
    printf("\n");

    printf("Vérification connaisance probable Alice et Bob");
    if (se_connaissent_proba(r,"Alice","Bob")){
    printf("Alice et Bob se connaissent probablement");
    }
    else{
        printf("Alice et Bob ne se connaissaent pas \"probablement\"");

    }
    printf("\n");
    // Libération de la mémoire
    relationFree(&r);

    return 0;
}*/


