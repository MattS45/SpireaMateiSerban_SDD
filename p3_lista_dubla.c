#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id, nrUsi;
    float pret;
    char *model, *numeSofer;
    unsigned char serie;
} Masina;

typedef struct Nod{ 
    Masina masina;
    struct Nod *next, *prev;
} Nod;

typedef struct {
    Nod *first, *last;
} ListaDubla;

Masina citireMasinaDinFisier(FILE* file) {
    char buffer[100];
    char sep[3] = ",\n";
    fgets(buffer,100,file);
    Masina m;
    char *aux = strtok(buffer,sep);
    m.id = atoi(aux);
    m.nrUsi = atoi(strtok(NULL,sep));
    m.pret = atof(strtok(NULL,sep));
    aux = strtok(NULL,sep);
    m.model = malloc(strlen(aux)+1);
    strcpy(m.model,aux);
    aux = strtok(NULL,sep);
    m.numeSofer = malloc(strlen(aux)+1);
    strcpy(m.numeSofer,aux);
    m.serie = *strtok(NULL,sep);
    return m;
}
void adaugaLaInceput(ListaDubla *lista, Masina masinaNoua) {
    Nod *nodNou = malloc(sizeof(Nod));
    nodNou->masina = masinaNoua;     // ✅ typo fix
    nodNou->prev = NULL;
    nodNou->next = lista->first;
    
    if (lista->first == NULL) {
        // lista era vidă → nodul nou e și primul și ultimul
        lista->last = nodNou;
    } else {
        // lista avea ≥ 1 nod → vechiul first are acum prev = nou
        lista->first->prev = nodNou;
    }
    
    lista->first = nodNou;
}
void adaugaLaSfarsit(ListaDubla *lista, Masina masinaNoua) {
    Nod *nodNou = malloc(sizeof(Nod));
    nodNou->masina = masinaNoua;     // ✅ typo fix
    nodNou->next = NULL;
    nodNou->prev = lista->last;
    
    if (lista->last == NULL) {
        // lista era vidă → nodul nou e și primul și ultimul
        lista->first = nodNou;
    } else {
        // lista avea ≥ 1 nod → vechiul last are acum next = nou
        lista->last->next = nodNou;
    }
    
    lista->last = nodNou;
}
ListaDubla citireListaDinFisier(const char *numeFisier) {
    ListaDubla lista = {NULL, NULL}; // inițializare cu first și last = NULL
    FILE *file = fopen(numeFisier, "r");
    while (!feof(file)) {
        Masina m = citireMasinaDinFisier(file);
        adaugaLaSfarsit(&lista, m); // adăugăm la sfârșit pentru a păstra ordinea din fișier
    }
    fclose(file);
    return lista;
}
void afisareMasina(Masina m) {
    printf("ID: %d\nNr. usi: %d\nPret: %.2f\nModel: %s\nNume sofer: %s\nSerie: %c\n",
           m.id, m.nrUsi, m.pret, m.model, m.numeSofer, m.serie);
}
void afisareLista(ListaDubla lista) {
    Nod *temp = lista.first;
    while (temp != NULL) {
        afisareMasina(temp->masina);
        temp = temp->next;
    }
}
void afisareListaInversa(ListaDubla lista) {
    Nod *temp = lista.last;
    while (temp != NULL) {
        afisareMasina(temp->masina);
        temp = temp->prev;
    }
}
void dezalocareLista(ListaDubla *lista) {
    Nod *temp = lista->first;
    while (temp != NULL) {
        Nod *aux = temp;
        temp = temp->next;
        free(aux->masina.model);
        free(aux->masina.numeSofer);
        free(aux);
    }
    lista->first = NULL;
    lista->last = NULL;
}
void stergereMinim(ListaDubla *lista) {
    if (lista->first == NULL) return;
    
    // PASUL 1: găsește nodul cu prețul minim
    Nod *nodMinim = lista->first;
    for (Nod *p = lista->first->next; p != NULL; p = p->next) {
        if (p->masina.pret < nodMinim->masina.pret) {
            nodMinim = p;
        }
    }
    
    // PASUL 2: delink (simetric, 4 cazuri)
    if (nodMinim->prev) 
        nodMinim->prev->next = nodMinim->next;
    else 
        lista->first = nodMinim->next;
    
    if (nodMinim->next) 
        nodMinim->next->prev = nodMinim->prev;
    else 
        lista->last = nodMinim->prev;
    
    // PASUL 3: free
    free(nodMinim->masina.model);
    free(nodMinim->masina.numeSofer);
    free(nodMinim);
}
int main() {
    ListaDubla ld = citireListaDinFisier("masini.txt");
    
    printf("=== INAINTE (first -> last) ===\n");
    afisareLista(ld);
    
    printf("\n=== INAPOI (last -> first) ===\n");
    afisareListaInversa(ld);
    
    stergereMinim(&ld);
    
    printf("\n=== DUPA STERGEREA MASINII MINIME ===\n");
    afisareLista(ld);
    
    dezalocareLista(&ld);
    return 0;
}