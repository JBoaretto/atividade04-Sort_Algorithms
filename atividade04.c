#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
    ---Alunos:---
    - Nome: João Pedro Boaretto
    nUSP: 16876293

    - Nome: Lorena Borges
    nUSP: 16883652
*/

/*
Critérios de ordenação:
    1) cor (ordem alfabética crescente)
    2) l   (crescente)
    3) g   (decrescente)
    4) idx (crescente) -> garante estabilidade em empates completos
*/

// Brinquedo
typedef struct brinquedo {
    char cor[21];
    float l;
    float g;
    int idx; // índice original
} Brinquedo;

// Função de comparação entre brinquedos
/*
    "Função pequena, otimizada e de uso interno ao arquivo (static), 
    que o compilador pode inserir diretamente nas chamadas (inline)
    para eliminar overhead de função."
*/
static inline int cmp_brinquedo(const Brinquedo *a, const Brinquedo *b) {
    int sc = strcmp(a->cor, b->cor);
    // a < b -> -1  |  a == b -> 0  |  a > b -> 1
    if (sc != 0) return sc;                 // cor crescente (alfabético)

    /* Forma usando operador ternário
    return (a->l < b->l) ? -1 : 1;
    return (a->g > b->g) ? -1 : 1;
    return (a->idx < b->idx) ? -1 : 1;
    */

    if (a->l < b->l) return -1;             // l crescente
    if (a->l > b->l) return  1;
    if (a->g > b->g) return -1;             // g decrescente
    if (a->g < b->g) return  1;
    // empate completo: preservar ordem de entrada
    if (a->idx < b->idx) return -1;
    if (a->idx > b->idx) return  1;
    return 0;
}

/* ---------- Algoritmos de Ordenaçao ---------- */
// Bubble Sort
void bubble_sort(Brinquedo *b, int n) {
    if (n <= 1) return;
    int flag = 1;
    for (int i = 0; i < n - 1 && flag; i++) {
        flag = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp_brinquedo(&b[j+1], &b[j]) < 0) {
                Brinquedo tmp = b[j];
                b[j] = b[j+1];
                b[j+1] = tmp;
                flag = 1;
            }
        }
    }
}

// Insertion Sort
void insertion_sort(Brinquedo *b, int n) {
    for (int i = 1; i < n; i++) {
        Brinquedo key = b[i];
        int j = i - 1;
        while (j >= 0 && cmp_brinquedo(&key, &b[j]) < 0) {
            b[j + 1] = b[j];
            j--;
        }
        b[j + 1] = key;
    }
}

// Merge Sort
void merge(Brinquedo *b, int l, int m, int r, Brinquedo *aux) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (cmp_brinquedo(&b[i], &b[j]) <= 0) aux[k++] = b[i++];
        else aux[k++] = b[j++];
    }
    // Copiar o auxiliar (aux) de volta para o original (b)
    while (i <= m) aux[k++] = b[i++];
    while (j <= r) aux[k++] = b[j++];
    for (int t = l; t <= r; t++) b[t] = aux[t];
}

void merge_sort_rec(Brinquedo *b, int l, int r, Brinquedo *aux) {
    if (l >= r) return;    // caso base
    int m = l + (r - l) / 2;
    merge_sort_rec(b, l, m, aux);   // left
    merge_sort_rec(b, m + 1, r, aux);    //right

    // se já está em ordem, evita merge (otimização)
    if (cmp_brinquedo(&b[m], &b[m+1]) <= 0) return;

    // juntar td
    merge(b, l, m, r, aux);
}

void merge_sort(Brinquedo *b, int n) {
    if (n <= 1) return;
    Brinquedo *aux = (Brinquedo*) malloc(n * sizeof(Brinquedo));
    if (aux == NULL) {
        printf("Erro de alocação de memória\n");
        return;
    }
    merge_sort_rec(b, 0, n - 1, aux);
    free(aux);
}

// Quick Sort
static inline void swap_b(Brinquedo *a, Brinquedo *b) { Brinquedo t = *a; *a = *b; *b = t; }

int median_of_three(Brinquedo *b, int x, int y, int z) {
    // retorna o índice do mediano segundo cmp_brinquedo
    int xy = cmp_brinquedo(&b[x], &b[y]);
    int xz = cmp_brinquedo(&b[x], &b[z]);
    int yz = cmp_brinquedo(&b[y], &b[z]);
    if ((xy <= 0 && yz <= 0) || (xy >= 0 && xz <= 0)) return y; // b[y] mediano
    if ((xz <= 0 && xy >= 0) || (xz >= 0 && yz >= 0)) return x; // b[x] mediano
    return z;
}

void quick_sort_rec(Brinquedo *b, int l, int r) {
    while (l < r) { 
        // pivot: mediana de três
        int m = l + (r - l) / 2;
        int piv_idx = median_of_three(b, l, m, r);
        Brinquedo pivot = b[piv_idx];

        // 3-way partition: < pivot | == pivot | > pivot
        int i = l, menor_pivot = l, maior_pivot = r;
        while (i <= maior_pivot) {
            int c = cmp_brinquedo(&b[i], &pivot);
            if (c < 0) { 
                swap_b(&b[menor_pivot], 
                &b[i]); menor_pivot++; 
                i++; 
            }
            else if (c > 0) { 
                swap_b(&b[i], &b[maior_pivot]); 
                maior_pivot--; 
            }
            else { 
                i++; 
            }
        }
        // Estado atual: [l..menor_pivot-1] < pivot, [menor_pivot..maior_pivot] == pivot, [maior_pivot+1..r] > pivot
        // Está dividido em 3 partes.

        // recursão na menor partição primeiro
        if ((menor_pivot - l) < (r - maior_pivot)) {
            if (l < menor_pivot - 1) quick_sort_rec(b, l, menor_pivot - 1);
            l = maior_pivot + 1;
        } else {
            if (maior_pivot + 1 < r) quick_sort_rec(b, maior_pivot + 1, r);
            r = menor_pivot - 1;
        }
    }
}

void quick_sort(Brinquedo *b, int n) {
    if (n <= 1) return;
    quick_sort_rec(b, 0, n - 1);
}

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

        b[i].idx = i;
    }


    // algoritmo de ordenação
    int alg;
    scanf("%d", &alg); 

    switch (alg)
    {
        case 1: // Bubble Sort
            bubble_sort(b, n);
            break;
        case 2: // Insertion Sort
            insertion_sort(b, n);
            break;
        case 3: // Merge Sort
            merge_sort(b, n);
            break;
        case 4: // Quick Sort
            quick_sort(b, n);
            break;
        default:
            break;
    }

    // Impressão dos índices ordenados
    for (int i = 0; i < n; i++) {
        printf("%d;", b[i].idx);
    }
    printf("\n");

    free(b);
    return 0;
}