//relations.c�: d�finit le point d'entr�e pour l'application .

typedef int bool;
#define false 0
#define true -1

#include "stdlib.h"
#include "memory.h"
#include "stdio.h"
#include "string.h"
#include "ctype.h"


typedef enum {
	FRERE = 2, COUSIN, PARENT, ONCLE, EPOUX, AMI, VIT, CONNAIT,
	CHEF, COLLEGUE, LOCATAIRE, TRAVAILLE, PROPRIETAIRE, SITUE, DECOUVERT
} rtype;

////////////////////////////////////////
// Exercice 1: Classement des Relations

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
    // Table statique par adressage associatif
    static  char *relationStrings[] = {
        [FRERE] = "frère ou sœur de",
        [COUSIN] = "cousin/cousine",
        [PARENT] = "père/mère",
        [ONCLE] = "oncle/tante",
        [EPOUX] = "époux/épouse",
        [AMI] = "ami de",
        [VIT] = "vit avec",
        [CONNAIT] = "connait",
        [CHEF] = "supérieur de",
        [COLLEGUE] = "collègue de",
        [LOCATAIRE] = "locataire",
        [TRAVAILLE] = "travaille à",
        [PROPRIETAIRE] = "propriétaire",
        [SITUE] = "situé à",
        [DECOUVERT] = "découvert à"
    };

    if (id >=2 && id <=16 ) {
        return relationStrings[id];
    }

	else{
		return "relation inconnue";
	}
}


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
        return NULL;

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
        return NULL;
	}
    queue->val=x;
	if (lst == NULL) {
        return queue;  // Si la liste est vide la queue devient  le nouvel élément  et est la liste
    }

	listeg courant=lst;
	while(courant->suiv!=NULL){
		courant=courant->suiv; //on parcourt la liste jusqu'à la fin
	}
	courant->suiv=queue; //on rattache la queue à la liste, dès qu'on arrive à la fin
	return lst;
}


listeg suptete(listeg lst)
{
	if (lst==NULL) {
		return NULL;
	}

	if (lst->suiv==NULL){
		return NULL;
	}
	listeg apres=lst->suiv; //NULL si lstn'a qu'un seul élément;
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
	listeg tmp=lst;
    while(tmp){
        if (comp(tmp->val,x)==0){
        	resultat=adjtete(resultat,tmp->val);
        }
        tmp=tmp->suiv;
    }
    return resultat;
}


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


//auxiliaire
//aux
char* toStringType(etype id){

    static char* TypeString[]={
        [PERSONNE]="personne",
        [OBJET]="objet",
        [ADRESSE]="adresse",
        [VILLE]="ville"
    };

    if (id<=4 && id >=1){
        return TypeString[id];
    }
    return "objet inconnu";
}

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
	if (*g==NULL){
		return ;
	}

	//detruire  de la liste de tous les noeuds
	//pour un noeud

    listeg noeudCourant = (*g)->lnoeuds; //liste de  tous les noeuds du graphe

    while (noeudCourant != NULL) { //on parcourt tous les noeuds du graphe
	//Pour chauq enoeud , on detruit ses arcs
        Sommet sommet = (Sommet)noeudCourant->val; //on trouve le sommet attaché au noeud


		//libérer les arcs du sommet
        listeg arcCourant = sommet->larcs; //on parcourt ses arcs : ceux qui sont donc en relation avec le sommet
		while (arcCourant != NULL) {
            Arc arc = (Arc)arcCourant->val; //on
			Entite entite=arc->x;
			free(entite); //on libère l'entité de l'arc
			free(arc); //on libère l'arc
            arcCourant = suptete(arcCourant);
        }
		//libère l'entité du sommet
		free(sommet->x); //on libère la mémoire de l'entité du sommet aussi
        free(sommet);
        noeudCourant = suptete(noeudCourant); //on supprim
    }
    free(*g); //on libère le pointeur
    *g = NULL;
}

//3.3 les comparaisons
//aux 
int compEntiteType(void *e, void *type){
    if (e==NULL){
		fprintf(stderr,"Erreur : Pointeur e est nul.\n");
		return 1;

	}
	if (((Entite)e)->nom==NULL){
		fprintf(stderr,"Erreur : Pointeur (Entite)e->nom est nul.\n");
		return 1;

	}
	if (type==NULL){
		fprintf(stderr, "Erreur : Pointeur string est NULL.\n");
        exit(EXIT_FAILURE);
	}

    etype identite = ((Entite)e)->ident; 
    //o si on a tout bon
    return  !(identite==(etype)type);


}
int compEntite(void *e, void *string)
{

	if (e==NULL){
		fprintf(stderr,"Erreur : Pointeur e est nul.\n");
		return 1;

	}
	if (((Entite)e)->nom==NULL){
		fprintf(stderr,"Erreur : Pointeur (Entite)e->nom est nul.\n");
		return 1;

	}
	if (string==NULL){
		fprintf(stderr, "Erreur : Pointeur string est NULL.\n");
        return 1;
	}

	char* chaine = ((Entite)e)->nom;
    return strcmp(chaine, (char*)string);
}


int compSommet(void *s, void *string)
{if (s == NULL) {
        fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return 1;
    }

    if (((Sommet)s)->x == NULL) {
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return 1;
        
    }

    if (((Sommet)s)->x->nom == NULL) {
        fprintf(stderr,"Erreur : Pointeur s est nul.\n");
        return 1;
    }
	char* chaine=((Sommet)s)->x->nom;
    return strcmp(chaine, (char*)string);
}

int compArc(void *a, void *string)
{
	if (a == NULL) {
        fprintf(stderr,"Erreur : Pointeur  a est nul.\n");
		return 1;
    }
    if (((Arc)a)->x== NULL || (((Arc)a)->x)->nom == NULL) {
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		return 1;
    }

	if (string==NULL){
		fprintf(stderr,"Erreur : Pointeur s est nul.\n");
		return 1;

	}
	char* chaine=((Arc)a)->x->nom;
	//strcpy(chaine,((Arc)a)->x->nom);
	return strcmp(chaine,(char*)string);
}
//3.4 ajout d'entites et de relations
void adjEntite(Relations g, char *nom, etype t)
{
		listeg trouve=listegnouv();
		//rechercher cet élement
		trouve=rech(g->lnoeuds,(void*)nom,compSommet); //on recherche l'élément dans la liste de sommets

		if (!trouve){
			Entite e=creerEntite(nom,t); //o crée l'entité;
			//on crée le sommet
			Sommet s=nouvSommet(e); //l'entité est rattachée au sommet
			g->lnoeuds=adjtete(g->lnoeuds,(void*)s);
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

    // Si aucun arc n'existe, on en crée un nouveaus
    Arc newArcsommet2 = nouvArc(sommet1->x, id);
    sommet2->larcs = adjtete(sommet2->larcs, newArcsommet2);

	//on libère la mémoire
	free(trouve1);
	free(trouve2);

}

////////////////////////////////////////
// Exercice 4: Explorer les relations entre personnes

//aux

/*void sommetFree(Sommet x){
	if (x==NULL){
		return ;
	}
	else{
		listeg arcs=x->larcs;
		while(arcs!=NULL){
			Arc arcCourant=(Arc)arcs->val;
			Entite entiteCourante=(Entite)arcCourant->x;
			free(entiteCourante);
			arcs=suptete(arcs);

		}
	}

}*/
Sommet trouveOuNULLSommet(Relations g, char* x) {
    if (g == NULL || g->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide\n");
        return NULL;
    }
    listeg trouve = rech(g->lnoeuds, (void*)x, compSommet);
	if (trouve==NULL){
		//fprintf(stderr,"Le sommet %s ne fait pas partie du graphe\n",x);
		return NULL;
	}
	else{
		Sommet sommet = (Sommet)trouve->val;
        free(trouve); // Libérer la mémoire allouée pour trouve
        return sommet;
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

	Arc arc=(Arc)trouveY->val;
	free(trouveY);
	return arc;
}


// 4.1 listes de relations
listeg en_relation(Relations g, char *x)
{
	if(g==NULL || x==NULL){
		return NULL;
	}
	//caster x en void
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
		//fprintf(stderr,"Relation entre les éléments %s  et %s non existants dans le graphe? Sérieusement ?\n",x,y);
		return false;

	}
	//sommetX->larcs->val; //arc
	listeg xdansY=rech(sommetY->larcs,(void*)x,compArc);
	if (xdansY == NULL) {
        //fprintf(stderr,"L'entité %s n'est pas trouvée dans un arc de %s.\n", x, y);
        return false;
    }

	listeg ydansX=rech(sommetX->larcs,(void*)y,compArc);
	if (ydansX == NULL){
        //fprintf(stderr,"L'entité %s n'est pas trouvée dans un arc de %s.\n", y, x);
        return false;
    }
	//free(ydansX); et
	//free(ydansX);
	free(xdansY);
	free(ydansX);
	return true;
}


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
	/*listeg tmp=resultat;
	while(resultat!=NULL){
		tmp=resultat;
		resultat=resultat->suiv;
	}

	detruire(resultat);
	return tmp;*/
	return resultat;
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
}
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
		listeg communs=chemin2(g,x,y);
		if (estvide(communs)){
			return false;
		}

		listeg tmpCommun=communs;
		while(!estvide(tmpCommun)){
			//on le caste en entité
			Entite commune =(Entite)tmpCommun->val;
			char* nomCommun=commune->nom;
			//si x est y ont un lien
			if (ont_lien_parente(g,x,nomCommun) && ont_lien_parente(g,y,nomCommun)){
				return true;
			}
			//on avance
			tmpCommun=tmpCommun->suiv;
		}
		detruire(communs);
		return false;
	}
}

// PRE CONDITION: les sommets correspondants �x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0

bool se_connaissent_proba(Relations g, char *x, char *y)
{
    bool connaissent_proba=false;

    if (g==NULL){
        fprintf(stderr,"graphe indexistant");
		return false;
    }
    if (se_connaissent(g,x,y)){
        return false;
    }

    else{
        //ils ont surement une connaissance commune
        //listes de relations de x et de y
        listeg communs=chemin2(g,x,y); //liste d'entités donc communes de X et de Y
        //listeg personnes;
        if (communs==NULL){
            return false;
        }

        //on ne doit garder que les personnes,

        listeg tmpCommuns=communs;
        while(tmpCommuns!=NULL){ //si l'entite est une personne
            Entite courante=(Entite)tmpCommuns->val;
            if (courante->ident==PERSONNE){
                //au moins une personne donc  un return dès que l'on trouve cette personne
                if ((ont_lien_parente(g,courante->nom,x) && (!ont_lien_parente(g,courante->nom,y))) || (ont_lien_parente(g,courante->nom,y) && (!ont_lien_parente(g,courante->nom,x)))){
                return true; //on sort de la boucle, le prog(ramme 
				}
			}
		tmpCommuns=tmpCommuns->suiv;
    }
	detruire(communs);
}

return connaissent_proba;
}


// PRE CONDITION: les sommets correspondants � x et y sont de type PERSONNE
// PRE CONDITION: strcmp(x,y)!=0

bool se_connaissent_peutetre(Relations g, char *x, char *y){

    if( g==NULL){
        fprintf(stderr,"Le graphe est vide");
		return false;
    }


    if (se_connaissent(g,x,y) || se_connaissent_proba(g,x,y)){
        return false;
    }

    else{
        listeg communs=chemin2(g,x,y);
        if (communs==NULL){
            //fprintf(stderr,"Aucune relation commune");
            return false;
        }
        else{
            return true;
        }

    }
}

////////////////////////////////////////
// Exercice 5: Affichages

//afficheEntite affiche le nom et le type, sous la forme : nom :type, par ex. KARL :personne
//afficheArc affiche sous la forme : -- rtype--> nom :type, par ex. --connait-->CHLOE:personne

void affichelg(listeg l, void(*aff)(void *))
{
    if (l==NULL){
        fprintf(stderr,"la liste à afficher est nulle");
		printf("\n");
        return;
    }
    listeg tmp=l;
   while(tmp!=NULL){
        aff(tmp->val);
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
    char* type=toStringType(entite->ident);

    //pour accréder à la relation il faudra caster l'entié en arc
    //Arc associe=(Arc)entite;
    //char* relMin=islower(associe->t);
    printf("%s :%s\n",entite->nom,type);

}

void afficheArc(void *x)
{   
    if(x==NULL){
        fprintf(stderr,"Ne peut pas afficher un arc nul");
    }
    //caster en arc
    Arc arc=(Arc)x;
    //Entite associe=(Entite)arc;

    //afficheArc affiche sous la forme : -- rtype--> nom :type, par ex. --connait-->CHLOE:personne
    const char* relation=toStringRelation(arc->t);
    printf("--%s-->",relation);
    afficheEntite((void*)arc->x);
}


////////////////////////////////////////
// Exercice 6: Parcours

/*listeg rech_str(listeg lst,void* x,int(*cmp)(const char*,const char*)){ //rechercher un void dans ma listedejaVU avec ma file pour le parcours du graphe
/*listeg rech_str(listeg lst,void* x,int(*cmp)(const char*,const char*)){ //rechercher un void dans ma listedejaVU avec ma file pour le parcours du graphe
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
}*/
}*/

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

/*
void affiche_degre_relations(Relations r, char *x) {
    if (r == NULL || r->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide.\n");
        return;
    }

    Sommet sommetX = trouveOuNULLSommet(r, x);
    if (sommetX == NULL) {
        fprintf(stderr, "L'entité %s n'existe pas dans le graphe.\n", x);
        return;
    }

    printf("%s\n", x);

    // Liste pour stocker les entités déjà visitées
    listeg visites = listegnouv();
    visites = adjtete(visites, sommetX);

    // Fonction récursive pour parcourir les relations avec chaque entité
    void parcoursRelations(Sommet s, int niveau) {
        listeg arcs = s->larcs;
        while (arcs != NULL) {
            Arc arc = tete(arcs);
            Entite entiteLiee = arc->x;

            // Affichage du niveau de relation
            printf("-- %d\n", niveau);

            // Affichage du nom de l'entité liée
            printf("%s\n", entiteLiee->nom);

            // Si l'entité n'a pas déjà été visitée, continuer la recherche récursive
            if (!rech(visites, entiteLiee, compEntite)) {
                visites = adjtete(visites, entiteLiee);
                parcoursRelations(trouveOuNULLSommet(r, entiteLiee->nom), niveau + 1);
            }

            arcs = suptete(arcs);
        }
    }

    // Appel initial de la fonction récursive
    parcoursRelations(sommetX, 1);

    // Libération de la mémoire utilisée par la liste des visites
    detruire(visites);
}*/


/*
void affiche_degre_relations(Relations r, char *x) {
    if (r == NULL || r->lnoeuds == NULL) {
        fprintf(stderr, "Le graphe est vide.\n");
        return;
    }

    Sommet sommetX = trouveOuNULLSommet(r, x);
    if (sommetX == NULL) {
        fprintf(stderr, "L'entité %s n'existe pas dans le graphe.\n", x);
        return;
    }

    printf("%s\n", x);

    // Liste pour stocker les entités déjà visitées
    listeg visites = listegnouv();
    visites = adjtete(visites, sommetX);

    // Fonction récursive pour parcourir les relations avec chaque entité
    void parcoursRelations(Sommet s, int niveau) {
        listeg arcs = s->larcs;
        while (arcs != NULL) {
            Arc arc = tete(arcs);
            Entite entiteLiee = arc->x;

            // Affichage du niveau de relation
            printf("-- %d\n", niveau);

            // Affichage du nom de l'entité liée
            printf("%s\n", entiteLiee->nom);

            // Si l'entité n'a pas déjà été visitée, continuer la recherche récursive
            if (!rech(visites, entiteLiee, compEntite)) {
                visites = adjtete(visites, entiteLiee);
                parcoursRelations(trouveOuNULLSommet(r, entiteLiee->nom), niveau + 1);
            }

            arcs = suptete(arcs);
        }
    }

    // Appel initial de la fonction récursive
    parcoursRelations(sommetX, 1);

    // Libération de la mémoire utilisée par la liste des visites
    detruire(visites);
}*/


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

    //int degre = 1;
    //int degre = 1;
	//int nbitérationsafficher=0;
	
		
	
    while (!estvide(file)) {
		int degre=longueur(file);
		printf("-- %d\n", degre);
		
        listeg relations = en_relation(r, (char*)file->val); //on examine ses relations de chaque tete de file
		//on commence ainsi par x
		
		
		
        for (listeg tmp = relations; tmp != NULL; tmp = tmp->suiv) {
			///file = suptete(file); on supprime chacun de ces éléments qu'on visite dans la file
            Arc relationcourante = (Arc)tmp->val;
            char *nomRelation = relationcourante->x->nom;

			

            if (!est_present(dejAffiche, (void*)nomRelation, strcmp)) {
				printf(" %s\n", nomRelation); //on affiche les relations à chaque niveau ici x
                
                file = adjqueue(file, (void*)nomRelation);//on n'ajoutera plus rien
                dejAffiche = adjqueue(dejAffiche, (void*)nomRelation); //on ajoutera
            }
        }
		degre++;
		file=suptete(file); //on le supprime après avoir cherché ses relation
    }
	
	detruire(file);
	detruire(dejAffiche);
}

int main()
{
	int i; //j;
	int i; //j;
	Relations r; relationInit(&r);
	// ajouter les entites de l'exemple
	char *tabe[] = {"KARL","LUDOVIC","CELINE","CHLOE","GILDAS","CEDRIC","SEVERINE",
		"PEUGEOT 106" ,"1, RUE DE LA RUE","STRASBOURG" };
	for (i = 0; i < 7; i++) adjEntite(r, tabe[i], PERSONNE);
	adjEntite(r, tabe[7], OBJET);
	adjEntite(r, tabe[8], ADRESSE); //?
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
	/*printf("%s est en relation avec:\n", tabe[0]);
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
	printf("\n\n");*/

	/*for (i = 0; i < 10; i++) for (j = i + 1; j < 10; j++)
	{
		printf("<%s> et <%s> ont lien de parente: %s\n",
			tabe[i], tabe[j], ont_lien_parente(r, tabe[i], tabe[j]) ? "vrai" : "faux");
	}
	printf("\n");
	printf("\n");
	for (i = 0; i < 7; i++)
	{
		for (j = i + 1; j < 7; j++)
		{
			printf("<%s> et <%s> se connaissent: %s\n",
			printf("<%s> et <%s> se connaissent: %s\n",
				tabe[i], tabe[j], se_connaissent(r, tabe[i], tabe[j]) ? "vrai" : "faux");
			printf("<%s> et <%s> se connaissent tres probablement: %s\n",
				tabe[i], tabe[j], se_connaissent_proba(r, tabe[i], tabe[j]) ? "vrai" : "faux");
				tabe[i], tabe[j], se_connaissent_proba(r, tabe[i], tabe[j]) ? "vrai" : "faux");
			printf("<%s> et <%s> se connaissent peut etre: %s\n",
				tabe[i], tabe[j], se_connaissent_peutetre(r, tabe[i], tabe[j]) ? "vrai" : "faux");
		}
		printf("\n");
	}*/
	affiche_degre_relations(r, tabe[3]);
	//affiche_degre_relations(r, "JULIA");
	relationFree(&r);

	printf("\nPRESS RETURN\n");
	char buff[64]; fscanf(stdin, "%s", buff);
    return 0;
}
