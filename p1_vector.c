#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id, nrUsi;
    float pret;
    char *model, *numeSofer;
    unsigned char serie;
} Masina;

Masina citireMasinaDinFisier(FILE* file){
    char buffer[100];
    char sep[3] =",\n";
    fgets(buffer, 100, file);
    Masina m;
    char * aux = strtok(buffer, sep);
    m.id = atoi(aux);
    m.nrUsi = atoi(strtok(NULL,sep));
    m.pret = atof(strtok(NULL,sep));

    aux = strtok(NULL,sep);
    m.model = malloc(strlen(aux)+1);
    strcpy(m.model, aux);

    aux = strtok(NULL,sep);
    m.numeSofer = malloc(strlen(aux)+1);
    strcpy(m.numeSofer, aux);

    m.serie = *strtok(NULL,sep);
    return m;
}

void adaugaMasinaInVector(Masina **masini, int *nrMasini, Masina masinaNoua){
    (*nrMasini)++;
    *masini = (Masina*)realloc(*masini, (*nrMasini)*sizeof(Masina));
    (*masini)[(*nrMasini)-1] = masinaNoua;
}
void citireVectorDinFisier(const char *numeFisier, int *nrMasini, Masina **masini){
    FILE *file = fopen(numeFisier, "r");
    while(!feof(file)){
        Masina m = citireMasinaDinFisier(file);
        adaugaMasinaInVector(masini, nrMasini, m);
    }
    fclose(file);
}
void afisareMasina(Masina m){
    printf("ID: %d\nNr. usi: %d\nPret: %.2f\nModel: %s\nNume sofer: %s\nSerie: %c\n",
           m.id, m.nrUsi, m.pret, m.model, m.numeSofer, m.serie);
}
void afisareVector (Masina **masini, int *nrMasini){
    for(int i = 0; i < (*nrMasini); i++){
        afisareMasina((*masini)[i]);
    }
}
int main(){
    int nrMasini = 0;
    Masina *masini = NULL;
    citireVectorDinFisier("masini.txt", &nrMasini, &masini);
    afisareVector(&masini, &nrMasini);
    return 0;
}