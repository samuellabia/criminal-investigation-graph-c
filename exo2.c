//relations.c�: d�finit le point d'entr�e pour l'application .

typedef int bool;
#define false 0
#define true -1

#include "stdlib.h"
#include "memory.h"
#include "stdio.h"
#include "string.h"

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
		exit(1);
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
typedef enum {
	FRERE = 2, COUSIN, PARENT, ONCLE, EPOUX, AMI, VIT, CONNAIT,
	CHEF, COLLEGUE, LOCATAIRE, TRAVAILLE, PROPRIETAIRE, SITUE, DECOUVERT
} rtype;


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
		exit(1);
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
        exit(1);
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
        exit(1);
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

int compEntite(void *e, void *string)
{

	if (e==NULL){
		fprintf(stderr,"Erreur : Pointeur e est nul.\n");
		exit(1);

	}
	if (((Entite)e)->nom==NULL){
		fprintf(stderr,"Erreur : Pointeur (Entite)e->nom est nul.\n");
		exit(1);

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
        exit(1);
    }

    if (((Sommet)s)->x == NULL) {
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        exit(1);
        
    }

    if (((Sommet)s)->x->nom == NULL) {
        fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        exit(1);
    }

    char chaine[LONG_NOM_MAX];
	strcpy(chaine,(((Sommet)s)->x)->nom);
    return strcmp(chaine, (char*)string);
}

	/*char* chaine=(((Sommet)s)->x)->nom;
	return strcmp(chaine,(char*)string);*/

int compArc(void *a, void *string)
{
	if (a == NULL) {
        fprintf(stderr,"Erreur : Pointeur  a est nul.\n");
		exit(1);
    }
    if (((Arc)a)->x== NULL || (((Arc)a)->x)->nom == NULL) {
        //cas où les pointeurs dans la structure Arc sont nuls
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		exit(1);
    }

	if (string==NULL){
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		exit(1);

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




    while(arcsommet1 != NULL){ //onparcourt la liste d'arcs de sommet1
        Arc arcNom1 = (Arc)arcsommet1->val;
        if(strcmp(arcNom1->x->nom,sommet1->x->nom)==0){ //si son nom est égal au 
            // Si un arc existe déjà, on met à jour le type de la relation
            arcNom1->t = id;
            return;
        }
        arcsommet1 = arcsommet1->suiv;
    }

    // Si aucun arc n'existe, on en crée un nouveau
    Arc newArcsommet1 = nouvArc((Entite)trouve2->val, id);
    sommet1->larcs = adjtete(sommet1->larcs, newArcsommet1);


	while(arcsommet2 != NULL){
        Arc arcNom2 = (Arc)arcsommet2->val;
        if(strcmp(arcNom2->x->nom,sommet1->x->nom)==0){
            // Si un arc existe déjà, on met à jour le type de la relation
            arcNom2->t = id;
            return;
        }
        arcsommet2 = arcsommet2->suiv; //on passe au suivant dans la liste d'arc
    }

    // Si aucun arc n'existe, on en crée un nouveau
    Arc newArcsommet2 = nouvArc((Entite)trouve1->val, id);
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
        exit(1);
    }
    struct s_node* trouve = rech(g->lnoeuds, (void*)x, compSommet);
	//soit rech a un probleme soit compEntite
	if (trouve==NULL){
		printf("Le sommet ne fait pas partie du graphe\n");
		return NULL;
	}
	else{
		return (Sommet)trouve->val;

	}
    
}
Sommet trouveSommet(Relations g, char *x,int(*comp)(void*,void*)){
	if (g == NULL || g->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide\n");
        exit(1);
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
}

// 4.1 listes de relations
listeg en_relation(Relations g, char *x)
{
	if(g==NULL){
		exit(1);
	}
	//caster x en void
	//struct s_node* sommetTrouve=listegnouv();
	Sommet sommetX=trouveOuNULLSommet(g,x);//on cherche x dans la liste il n
	if (sommetX==NULL){
		fprintf(stderr,"pas de sommet ayant comme nom %s dans ce graphe\n",x);
		exit(1);
	}

	// Retourner la liste des arêtes (relations) associées à l'entité x
	return sommetX->larcs;
}

//auxiliaire
bool existeRelation(Relations g,char* x,char* y){

	Sommet sommetX=trouveOuNULLSommet(g,x); //on cherche x et y 
	Sommet sommetY=trouveOuNULLSommet(g,y);

	if (sommetX==NULL || sommetY==NULL){
		fprintf(stderr,"Relation entre deux éléments non existants dans le graphe? Sérieusement ?\n");
		exit(1);

	}
	//sommetX->larcs->val; //arc
	listeg xdansy=rech(sommetY->larcs,(void*)x,compArc);
	if (xdansy == NULL) {
        printf("L'entité %s n'est pas trouvée dans un arc de %s.\n", x, y);
        return false;
    }

	listeg ydansx=rech(sommetX->larcs,(void*)y,compArc);
	if (ydansx == NULL) {
        printf("L'entité %s n'est pas trouvée dans un arc de %s.\n", y, x);
        return false;
    }

	return true;
}

//auxiliaire



/*
bool existesommet(Relations g,char* x){
	if (g==NULL || g->lnoeuds==NULL){ //le cas fatal
		fprintf(stderr,"Le graphe est vide");
		exit(1);
	}
	struct s_node* trouve=rech(g->lnoeuds,(void*)x,compSommet);
	return trouve;

}

Sommet trouveSommet(Relations g, char* x){
	if (existesommet(g,x)){


	}
	else{
		fprintf(stderr,"Le sommet n'existe pas");
		exit(1);
	}
}
*/


listeg chemin2(Relations g, char *x, char *y)
{
	if (g==NULL || g->lnoeuds==NULL){
		fprintf(stderr,"Les entités n'existent pas");
		exit(1);
		
	}

	listeg resultat=listegnouv(); //contiendra les entités z ayant une relation avec x et y

	//trouver x et y dans le graphe
	/*struct s_node* trouveX=rech(g->lnoeuds,(void*)x,compEntite);
	struct s_node* trouveY=rech(g->lnoeuds,(void*)y,compEntite);
	
	if (trouveX==NULL ||trouveY==NULL){ //si l'un de deux ou ensemble
		fprintf(stderr,"Les entités n'existent pas");
		exit(1);
		
	}

	Sommet sommetX=trouveX->val;
	Sommet sommetY=trouveY->val;*/

	Sommet sommetX=trouveOuNULLSommet(g,x);
	Sommet sommetY=trouveOuNULLSommet(g,y);

	if (sommetX==NULL ||sommetY==NULL){ //si l'un de deux ou ensemble
		fprintf(stderr,"Les entités n'existent pas");
		exit(1);
		
	}
	//on parcuourt le sommets
	while(g->lnoeuds!=NULL){
		//on ajoute les entités et entités avec val
		struct s_node* noeudZ=g->lnoeuds;
		Sommet sommetZ=noeudZ->val;
		Entite entiteZ=sommetZ->x;
		if (sommetZ!=sommetY && sommetZ!=sommetX){ //z différent de x et de y
			if(existeRelation(g,x,sommetZ->x->nom) && existeRelation(g,y,sommetZ->x->nom)){
				resultat=adjtete(resultat,entiteZ);

			}
		}

		//on passe au noeud suivant
		g->lnoeuds=g->lnoeuds->suiv;
	}
	return resultat; //on renvoie la liste
}




// 4.2 verifier un lien de parente
// PRE CONDITION: strcmp(x,y)!=0


bool ont_lien_parente(Relations g, char *x, char *y)
{ //pas fini
	if(existeRelation(g,x,y)){

	}

	return false;
}

// 4.3 tester connaissances
// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0
bool se_connaissent(Relations g, char *x, char *y)
{
	return false;
}
// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0
bool se_connaissent_proba(Relations g, char *x, char *y)
{
	return false;
}
// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0
bool se_connaissent_peutetre(Relations g, char *x, char *y)
{
	return false;
}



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


//DEBOGAGE 

void afficherEntites(Relations g) {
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
}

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
        Sommet sommet = (Sommet)chemins->val;
        printf("Chemin trouvé: Entité: %s\n", sommet->x->nom);
        chemins = chemins->suiv;
    }
	if(chemins==NULL){
		printf("Chemin non trouvé\n"); //doit normalement donner BOB
	}

    // Libération de la mémoire
    relationFree(&r);

    return 0;
}