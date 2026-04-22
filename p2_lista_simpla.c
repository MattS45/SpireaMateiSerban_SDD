#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id, nrUsi;
    float pret;
    char *model, *numeSofer;
    unsigned char serie;
} Masina;

typedef struct Nod {
    Masina masina;
    struct Nod *next;
} Nod;

Masina citireMasinaDinFisier(FILE* file) {
    char buffer[100];
    char sep[3] = ",\n";
    fgets(buffer,100,file);
    Masina m;
    char *aux = strtok(buffer, sep);
    m.id = atoi(aux);
    m.nrUsi = atoi(strtok(NULL,sep));
    m.pret = atof(strtok(NULL,sep));

    aux = strtok(NULL,sep);
    m.model = malloc(strlen(aux) +1);
    strcpy(m.model,aux);

    aux = strtok(NULL,sep);
    m.numeSofer = malloc(strlen(aux)+1);
    strcpy(m.numeSofer,aux);

    m.serie = *strtok(NULL,sep);
    return m;
}
void adaugaInLista(Nod **cap, Masina masinaNoua){
    if(*cap != NULL){
        Nod *nodNou = malloc(sizeof(Nod));
        nodNou ->masina = masinaNoua;
        nodNou->next = NULL;
        Nod *temp = *cap;
        while(temp->next != NULL){
            temp = temp->next;
        }
        temp->next = nodNou;
    }
    else {
        *cap = malloc(sizeof(Nod));
        (*cap)->masina = masinaNoua;
        (*cap)->next = NULL;
    }
}
void citireListaDinFisier( const char *numeFisier, Nod **cap){
    FILE * file =  fopen(numeFisier, "r");
    while(!feof(file)){
        Masina m = citireMasinaDinFisier(file);
        adaugaInLista(cap, m);
    }
    fclose(file);
}
void afisareMasina(Masina m){
    printf("ID: %d\nNr. usi: %d\nPret: %.2f\nModel: %s\nNume sofer: %s\nSerie: %c\n",
           m.id, m.nrUsi, m.pret, m.model, m.numeSofer, m.serie);
}
void afisareLista(Nod *cap){
    Nod *temp = cap;
    while(temp != NULL){
        afisareMasina(temp->masina);
        temp = temp->next;
    }
}
void stergeSerie(Nod **cap, unsigned char serie){
    while (*cap && (*cap)->masina.serie == serie) {
        Nod *aux = *cap;
        *cap = (*cap)->next;
        free(aux->masina.model);
        free(aux->masina.numeSofer);
        free(aux);
    }
    
    if (*cap == NULL) return;   
    Nod *temp = *cap;
    while (temp->next) { 
        if (temp->next->masina.serie == serie) {
            Nod *aux = temp->next;
            temp->next = aux->next;
            free(aux->masina.model);
            free(aux->masina.numeSofer);
            free(aux);
        }
        else {   
            temp = temp->next;
        }
    }
}
void dezalocareLista(Nod **cap){
    while (*cap) {
        Nod *aux = *cap;
        *cap = (*cap)->next;
        free(aux->masina.model);
        free(aux->masina.numeSofer);
        free(aux);
    }
    *cap = NULL;
}
int main() {
    Nod *cap = NULL;     
    citireListaDinFisier("masini.txt", &cap);
    
    printf("=== LISTA INITIALA ===\n");
    afisareLista(cap);
    
    stergeSerie(&cap, 'A');
    
    printf("\n=== DUPA STERGEREA SERIEI 'A' ===\n");
    afisareLista(cap);
    
    dezalocareLista(&cap);
    return 0;
}
