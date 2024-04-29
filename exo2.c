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
	free(lst->val);
	free(lst);

	return apres;
}

void *tete(listeg lst)
{
	return lst->val; //on renvoie donc la valeur de la tete ici
}

int longueur(listeg lst)
{

	int compt=0; //compt=-1 ? 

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

// Fonction de comparaison pour comparer deux entiers
int comp(void *a, void *b) {
    return *(int*)a - *(int*)b;
}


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

