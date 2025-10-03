#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Bubble Sort
// Insertion Sort
// Merge Sort
// Quick Sort

// Brinquedo
typedef struct brinquedo {
    char cor[21];
    float l;
    float g;
} Brinquedo;

int main(){
    int n;
    scanf("%d", &n);    // n brinquedos

    char c; // Consumir o '\n'
    while ((c = getchar()) != '\n' && c != EOF);

    Brinquedo *b = (Brinquedo *)malloc(n * sizeof(Brinquedo));

    char linha[35];
    for(int i = 0; i < n; i++){
        fgets(linha, 35, stdin);

        sscanf(linha, "%20s %f %f",
                b[i].cor,
                &b[i].l,
                &b[i].g);
    }

    for (int i = 0; i < n; i++)
    {
        printf("%f - ", b[i].l);
    }
    
    return 0;
}