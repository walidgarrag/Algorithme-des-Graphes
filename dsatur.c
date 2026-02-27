#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NMAX 200
int adj[NMAX][NMAX];
int couleur[NMAX][NMAX];
int nb_couleurs[NMAX];
int N;

void generegraphe(int n, int p) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int r = rand() % 100;
            adj[i][j] = adj[j][i] = (r < p) ? 1 : 0;
        }
        adj[i][i] = 0;
    }
}

int distance(int src, int dest) {
    int visited[NMAX] = {0}, dist[NMAX] = {0};
    int queue[NMAX], front = 0, rear = 0;
    visited[src] = 1;
    queue[rear++] = src;

    while (front < rear) {
        int curr = queue[front++];
        for (int i = 0; i < N; i++) {
            if (adj[curr][i] && !visited[i]) {
                visited[i] = 1;
                dist[i] = dist[curr] + 1;
                queue[rear++] = i;
                if (i == dest) return dist[i];
            }
        }
    }
    return NMAX + 1;
}

int estValide(int x, int couleursChoisies[], int b, int a) {
    for (int y = 0; y < N; y++) {
        if (y != x && nb_couleurs[y] > 0) {
            int d = distance(x, y);
            int commun = 0;
            for (int i = 0; i < b; i++) {
                for (int j = 0; j < nb_couleurs[y]; j++) {
                    if (couleursChoisies[i] == couleur[y][j]) commun++;
                }
            }
            if (commun >= d) return 0;
        }
    }
    return 1;
}

int colorRR(int sommet, int a, int b) {
    if (sommet == N) return 1;
    for (int c = 1; c <= a - b + 1; c++) {
        int couleursChoisies[10];
        for (int i = 0; i < b; i++) couleursChoisies[i] = c + i;
        if (estValide(sommet, couleursChoisies, b, a)) {
            for (int i = 0; i < b; i++) couleur[sommet][i] = couleursChoisies[i];
            nb_couleurs[sommet] = b;
            if (colorRR(sommet + 1, a, b)) return 1;
        }
    }
    return 0;
}

int chi_b(int b) {
    int a = b;
    while (1) {
        for (int i = 0; i < N; i++) nb_couleurs[i] = 0;
        if (colorRR(0, a, b)) return a;
        a++;
    }
}

int nbAretes() {
    int total = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (adj[i][j]) total++;
    return total;
}

int main() {
    int b, p;
    srand(time(NULL)); // Initialisation

    printf("=== Test de performance de chi_b(G) ===\n");
    printf("Valeur de b (couleurs/ton) : ");
    scanf("%d", &b);
    printf("Probabilité d’arête (0–100) : ");
    scanf("%d", &p);

    printf("\n%-5s %-8s %-10s %-12s\n", "N", "a", "Arêtes", "Temps (s)");
    printf("-----------------------------------------\n");

    for (N = 5; N <= NMAX; N++) {
        generegraphe(N, p);

        clock_t debut = clock();
        int a = chi_b(b);
        clock_t fin = clock();

        double temps = (double)(fin - debut) / CLOCKS_PER_SEC;
        int aretes = nbAretes();

        printf("%-5d %-8d %-10d %-12.4f\n", N, a, aretes, temps);

        // Si ça dépasse 10 secondes, on arrête
        if (temps > 10.0) {
            printf("  Trop lent, arrêt automatique.\n");
            break;
        }
    }

    printf("-----------------------------------------\n");
    return 0;
}
