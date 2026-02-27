#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>  // Pour affichage propre du tableau
// 
using namespace std;

const int MAX_N = 10; // Nombre maximal de sommets testés
const int MAX_B = 5;  // Nombre maximal de b testés
const int p = 50;     // Probabilité d’arête fixée à 50%

int adj[MAX_N][MAX_N];  // Matrice d’adjacence du graphe
vector<int> couleur[MAX_N];  // Chaque sommet a un ensemble de couleurs

// Générer un graphe aléatoire G(n, p)
void generegraphe(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int pb = rand() % 100;
            if (pb < p) {
                adj[i][j] = 1;
                adj[j][i] = 1; // Graphe non orienté
            } else {
                adj[i][j] = 0;
                adj[j][i] = 0;
            }
        }
        adj[i][i] = 0;
    }
}

// Algorithme glouton pour (a, b)-coloration
int ColorTons(int n, int b) {
    int couleurMax = 0;

    for (int x = 0; x < n; x++) {
        bool couleursUtilisees[100] = {false};  // Marquer les couleurs utilisées par les voisins
        vector<int> couleursChoisies;           // Les couleurs attribuées au sommet x

        // Collecter toutes les couleurs déjà utilisées par les voisins
        for (int y = 0; y < n; y++) {
            if (adj[x][y]) { // Si y est voisin de x
                for (int j = 0; j < (int)couleur[y].size(); j++) {
                    couleursUtilisees[couleur[y][j]] = true;
                }
            }
        }

        // Sélectionner `b` couleurs distinctes
        int c = 1;
        while ((int)couleursChoisies.size() < b) {
            if (!couleursUtilisees[c]) { // Si c n'est pas utilisée par un voisin
                couleursChoisies.push_back(c);
            }
            c++;
        }

        // Affecter les couleurs au sommet x
        couleur[x].clear();
        for (int i = 0; i < b; i++) {
            couleur[x].push_back(couleursChoisies[i]);
        }

        // Mettre à jour la plus grande couleur utilisée
        couleurMax = max(couleurMax, c - 1);
    }

    return couleurMax; // Retourne `a`
}

// Fonction de test pour afficher un tableau des résultats
void testerColorTons() {
    cout << "\nTableau des valeurs de a en fonction de n et b (p = 50%)\n\n";

    // En-tête du tableau
    cout << setw(8) << "n\\b";
    for (int b = 1; b <= MAX_B; b++) {
        cout << setw(8) << b;
    }
    cout << endl;

    cout << string(8 + MAX_B * 8, '-') << endl;  // Ligne de séparation

    // Parcours de `n` et `b` pour remplir le tableau
    for (int n = 5; n <= MAX_N; n++) {
        cout << setw(8) << n;  // Affiche `n` dans la première colonne

        for (int b = 1; b <= MAX_B; b++) {
            generegraphe(n);  // Générer un graphe aléatoire
            int a = ColorTons(n, b);  // Exécuter l'algorithme
            cout << setw(8) << a;  // Afficher `a` dans la case correspondante
        }
        cout << endl;
    }
}

int main() {
    srand(time(NULL));  // Initialisation de la graine aléatoire

    testerColorTons();  // Exécute le test et affiche le tableau

    return 0;
}
