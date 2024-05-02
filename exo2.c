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

listeg rech(listeg lst, void *x, int(*comp)(void *, void *))
{
    listeg resultat=listegnouv();

    while(lst){
        if (comp(x,lst->val)==0){
        resultat=adjtete(resultat,lst->val);
        }
        lst=lst->suiv;
    }
    return resultat;
}

// Fonction de comparaison pour comparer deux entiers?
int comp(void *a, void *b) {
    return *(int*)a - *(int*)b;
}


/* TEST N1 QUI MARCHAIT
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
    listeg res = rech(lst, &x, comp);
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
}
*/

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
        exit(EXIT_FAILURE);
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
        exit(EXIT_FAILURE);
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
/*void relationFree(Relations *g)
{
    while((*g)->lnoeuds!=NULL){ 
        listeg tmp1 = (*g)->lnoeuds;
        Sommet sommet1 = ((Sommet)(tmp1->val));

//free l'entite du sommet
		free((Entite)((Sommet)(*g)->lnoeuds->val)->x);

        while(sommet1->larcs!=NULL){ 
            listeg tmp2 = sommet1->larcs;
            //Arc arc = (Arc)(tmp2->val);
            //Entite entite = (Entite)arc->x;

			free((Entite)((Arc)(((*g)->lnoeuds)->val))->x);
			free(((Arc)(((*g)->lnoeuds)->val)));
            //free(entite);
            //free(arc);

            sommet1->larcs = tmp2->suiv;
            //free(tmp2);
        }

		detruire(((Sommet)(tmp1->val))->larcs); //o détruit la liste

        (*g)->lnoeuds = tmp1->suiv;
        free(tmp1);
    }

	detruire((*g)->lnoeuds);
    free(*g); 
}



//MA VERSION

void relationFree(Relations *g)
{
	//détuire du plus petit au plus grand

	//donc détuire la liste d'arcs de chaque sommet,ainsi une boucle pour chaque sommet
	while((*g)->lnoeuds!=NULL){ //tant qu'il y a encore des sommets
	
		listeg tmp1 =(*g)->lnoeuds; //tmp pointe vers le sommet de la liste

		Sommet sommet=((Sommet)(tmp1->val));//on arrive au sommet

		//on doit libérer les entités , les arcs et ce meme sommet à la fin

		//ENTITES

		//celle du sommet elle-meme
		free(sommet->x); //1

		//or le sommet a  une liste d'arcs ,on devra la détruire , mais avant, détruisons les entités et les arcs

		while(sommet->larcs!=NULL){ //on parccourt cette liste

		//on ne veut pas non plus changer le sommet , donc on crée un tampon

			listeg tmp2=sommet->larcs;
			//free entite d'abord

			//Arc arc=(Arc)(tmp2->val);

			//Entite entite=(Entite)arc->x;

			free((Entite)((Arc)(((*g)->lnoeuds)->val))->x); //2
			free(((Arc)(((*g)->lnoeuds)->val))); //3
			tmp2=tmp2->suiv;
		}
		//pour chaque sommet on détruit sa liste d'arcs après

		detruire(sommet->larcs);//4
		
		//on détruit les entités, les arcs et les sommets
		//on détuit l'entité de chaque sommet

//(*g)->lnoeuds->val on est au 1er sommet 
	//on free le sommet courant
	free(tmp1->suiv);//5
	tmp1=tmp1->suiv; //on passe au sommet suivant
	}


	detruire((*g)->lnoeuds); //6 on détruit la liste de noeuds une fois qu'on a libéré tus l'espace sommet arc et entite
	//on détruit enfin le pointeur
	free(*g); //7 car on a effectué un malloc avec *g;
}



//VERSION DE CHATGPT

void relationFree(Relations *g)
{
    while((*g)->lnoeuds!=NULL){ 
        listeg tmp1 = (*g)->lnoeuds; 
        Sommet sommet = ((Sommet)(tmp1->val));

        while(sommet->larcs!=NULL){ 
            listeg tmp2 = sommet->larcs;
            Arc arc = (Arc)(tmp2->val);
            Entite entite = (Entite)arc->x;

            free(entite);
            free(arc);

            listeg nextArc = tmp2->suiv;
            free(tmp2);
            sommet->larcs = nextArc;
        }

        detruire(sommet->larcs);

        listeg nextNode = tmp1->suiv;
        free(tmp1);
        (*g)->lnoeuds = nextNode;
    }

    free(*g); 
}*/


void relationFree(Relations *g)
{
    while((*g)->lnoeuds!=NULL){ 
        listeg tmp1 = (*g)->lnoeuds; 
        Sommet sommet = ((Sommet)(tmp1->val));

        while(sommet->larcs!=NULL){ 
            listeg tmp2 = sommet->larcs;
            //Arc arc = (Arc)(tmp2->val);
            //Entite entite = (Entite)arc->x;

            listeg nextArc = tmp2->suiv;

            //free(entite);
			free((Entite)(((Arc)(tmp2->val))->x));    ;
            //free(arc);
			free(((Sommet)(tmp2->val))->larcs->val);
            //free(tmp2);
			free((sommet->larcs));

            sommet->larcs = nextArc;
        }

        listeg nextNode = tmp1->suiv;

        //free(sommet->x);
        //free(tmp1);
		//free((*g)->lnoeuds);

        (*g)->lnoeuds = nextNode;
    }

    free(*g); 
}


//3.3 les comparaisons
int compEntite(void *e, void *string)
{
	//on caste d'abord e
	char* chaine=((Entite)e)->nom;

	return strcmp(chaine,(char*)string); //on doit aussi caster string en char*
}

int compSommet(void *s, void *string)
{
	char* chaine=(((Sommet)s)->x)->nom;
	return strcmp(chaine,(char*)string);
}

int compArc(void *a, void *string)
{
	char* chaine=(((Arc)a)->x)->nom;
	return strcmp(chaine,(char*)string);
}

//3.4 ajout d'entites et de relations

void adjEntite(Relations g, char *nom, etype t)
{

	if (g!=NULL){
		
		listeg trouve=listegnouv();

		//rechercher cet élement

		trouve=rech(g->lnoeuds,nom,compEntite); //on recherche l'élément dans la liste de sommets

		if (!trouve){
			Entite e=creerEntite(nom,t); //o crée l'entité;
			//on crée le sommet
			Sommet s=nouvSommet(e); //l'entité est rattachée au sommet

			//ajouter ce sommet dans le graphe
			//=> créer un struct snode

			listeg noeud=(listeg)(calloc(1,sizeof(struct s_node)));
			if (noeud==NULL){
				fprintf(stderr,"Erreur lors de la création du noeud sans adjEntite");
				exit(1);
			}
			noeud->val=s;
			g->lnoeuds=adjtete(g->lnoeuds,(void*)noeud);
	}

	}





}
// PRE CONDITION: id doit �tre coh�rent avec les types des sommets correspondants � x et y
//                p.ex si x est de type OBJET, id ne peut pas etre une relation de parente
// PRE CONDITION: strcmp(nom1,nom2)!=0


void adjRelation(Relations g, char *nom1, char *nom2, rtype id)
{
    //on aurait du commparer les arcs plutot
	//on les recherche d'abord

	listeg trouve1=rech(g->lnoeuds,(void*) nom1,compEntite); //on vérifie q'ils existent en tant qu'entité
	listeg trouve2=rech(g->lnoeuds,(void*) nom2,compEntite);


    if (trouve1!=NULL && trouve2!=NULL){

		//rien ne garantit qu'ils sont en relation s'ils sont trouvés dans le meme graphe, alors vérifions

		if ()
		{
			/* code */
		}
		

        {



        }
    }
}
	//listeg trouve2=rech(g->lsommets,(void*) nom2,compEntite);

    //on vérifie qu'ils existent en tant qu'arcs

    
	
/*
	if (trouve1!=NULL && trouve2!=NULL){ //aucuun risque de caster car on suppose que les entités sont uniques , donc trouve1 et trouve2 auront au max 1 élément
		//si trouvé on met à jour la relation,
		

	}

	else if (trouve1==NULL && trouve2==NULL){



    

        //betise sur betise 
		//sinon on crée un arc avec l nom2
		Arc a=nouvArc((Entite)trouve2->val,id);

		//on ajoute
		((Sommet)trouve1->val)->larcs = adjtete(((Sommet)trouve1->val)->larcs, a);


	}
}*/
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
