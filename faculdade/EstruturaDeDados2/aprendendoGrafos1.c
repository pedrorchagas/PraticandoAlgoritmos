#include<stdio.h>
#include<stdlib.h>

#define MAX 5

int grafos[MAX][MAX] = {0};
int n = 0;

void addAresta(int vertice1, int vertice2) {
    grafos[vertice1][vertice2] = 1;
    grafos[vertice2][vertice1] = 1;
}

int main() {
    int amigo1, amigo2;
    int qntPerguntas = 0;
    int i = 0, j = 0;

    printf("Escreva as amizade: \n");
    for(i = 0; i < MAX; i++) {
        scanf("%d %d", &amigo1, &amigo2);
        addAresta(amigo1, amigo2);
    }

    // mostrar o mais popular

    int amigoPopular = -1, amizadesPopular = -1, amizadesAux = 0;
    for (i = 0; i < MAX; i++) {
        amizadesAux = 0;
        for (j = 0; j < MAX; j++) {
            if (grafos[i][j]) amizadesAux += 1;
        }
        if (amizadesAux > amizadesPopular) {
            amizadesPopular = amizadesAux;
            amigoPopular = i;
        }
    }
    printf("Amigo popular %d\n", amigoPopular);

    scanf("%d", &qntPerguntas);

    for (i = 0; i < qntPerguntas; i++) {
        scanf("%d %d", &amigo1, &amigo2);

        if (grafos[amigo1][amigo2]) {
            printf("SIM\n");
        } else {
            printf("NÃO\n");
        }
    }


    return 0;
}