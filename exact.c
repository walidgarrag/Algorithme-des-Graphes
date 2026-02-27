#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>


#define MAX_N 20
#define MAX_A 30
#define MAX_B 5

int n; // nombre de sommets
int b; // nombre de couleurs par sommet
int adj[MAX_N][MAX_N]; // matrice d'adjacence
int dist[MAX_N][MAX_N]; // matrice des distances
int couleurs[MAX_N][MAX_B]; // couleurs par sommet

void generegraphe(int p) {
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++) {
            int r = rand() % 100;
            if (r < p) adj[i][j] = adj[j][i] = 1;
            else adj[i][j] = adj[j][i] = 0;
        }
    for (int i = 0; i < n; i++) adj[i][i] = 0;
}

// BFS pour distance entre x et tous les autres
void calculeDistances() {
    for (int src = 0; src < n; src++) {
        int visiter[MAX_N] = {0};
        int queue[MAX_N], front = 0, rear = 0;
        dist[src][src] = 0;
        visiter[src] = 1;
        queue[rear++] = src;

        while (front < rear) {
            int u = queue[front++];
            for (int v = 0; v < n; v++) {
                if (adj[u][v] && !visiter[v]) {
                    dist[src][v] = dist[src][u] + 1;
                    visiter[v] = 1;
                    queue[rear++] = v;
                }
            }
        }

        // Si unreachable
        for (int v = 0; v < n; v++) {
            if (!visited[v]) dist[src][v] = MAX_N + 1;
        }
    }
}


// Vérifie que l'ensemble de couleurs candidate est valide pour x
bool estValide(int x, int set[], int a) {
    for (int y = 0; y < n; y++) {
        if (y == x) continue;
        int d = dist[x][y];
        if (d > n) continue; // pas connecté
        int commun = 0;
        for (int i = 0; i < b; i++) {
            for (int j = 0; j < b; j++) {
                if (couleurs[y][j] == set[i]) commun++;
            }
        }
        if (commun >= d) return false;
    }
    return true;
}

// Génère récursivement toutes les combinaisons de b couleurs dans [1..a]
bool genereCombinaisons(int a, int x) {
    int indices[MAX_B];
    for (int i = 0; i < b; i++) indices[i] = i + 1;

    while (1) {
        if (estValide(x, indices, a)) {
            for (int i = 0; i < b; i++) {
                couleurs[x][i] = indices[i];
            }
            return true;
        }

        // Générer prochaine combinaison
        int i = b - 1;
        while (i >= 0 && indices[i] == a - b + 1 + i) i--;
        if (i < 0) break;
        indices[i]++;
        for (int j = i+1; j < b; j++)
            indices[j] = indices[j-1] + 1;
    }
    return false;
}


// Algorithme glouton DSATUR-ton simplifié
int dsaturTons() {
    int a = b;
    while (1) {
        memset(couleurs, 0, sizeof(couleurs));
        bool ok = true;
        for (int x = 0; x < n; x++) {
            if (!genereCombinaisons(a, x)) {
                ok = false;
                break;
            }
        }
        if (ok) return a;
        a++;
        if (a > MAX_A) {
            printf("Échec : trop de couleurs nécessaires\n");
            exit(1);
        }
    }
}


void afficherGraphe() {
    printf("Matrice d'adjacence :\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }
}

void afficherColoration(int a) {
    printf("\n(a, %d)-coloration obtenue avec a = %d\n", b, a);
    for (int i = 0; i < n; i++) {
        printf("Sommet %d : { ", i);
        for (int j = 0; j < b; j++)
            printf("%d ", couleurs[i][j]);
        printf("}\n");
    }
}


int main() {
    srand(time(NULL));

    printf("Nombre de sommets ? "); scanf("%d", &n);
    printf("Valeur de b (tons) ? "); scanf("%d", &b);
    int p;
    printf("Probabilité d’arête (0–100) ? "); scanf("%d", &p);

    generegraphe(p);
    afficherGraphe();
    calculeDistances();

    int a = dsaturTons();
    afficherColoration(a);

    return 0;
}
