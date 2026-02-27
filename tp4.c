#include <cstdlib>
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>

using namespace std;

// g++ tp3.c -Wall -o tp3

int p;
const int n = 10; // nombre de sommets
int adj[n][n]; // matrice d'adjacence du graphe
int couleur1[n]; // couleurs des sommets pour l'agorithme exact
int couleur2[n]; // couleurs des sommets pour l'agorithme glouton
int couleur3[n]; // couleurs des sommets pour l'agorithme DSATUR
bool trouve = false; // permet de stopper l'algorithme exact quand une coloration a ete trouvee

//exo1
void generegraphe(int n, int p) {
 for (int i = 0; i < n; i++) {
 for (int j = i + 1; j < n; j++) {
 int pb = rand() % 100;
 if (pb < p) {
 adj[i][j] = 1;
 adj[j][i] = 1; //graphe non orienté
 } else {
 adj[i][j] = 0;
 adj[j][i] = 0;
 }
 }
 adj[i][i] = 0;
 }
}

//affichage du graphe
void afficherGraphe(int n) {
 for (int i = 0; i < n; i++) {
 cout << "sommet " << i << " : ";
 for (int j = 0; j < n; j++) {
 cout << adj[i][j] << " ";
 }
 cout << endl;
 }
}

//verifie si on peut attribuer la couleur c au sommet x
bool convient(int x, int c){
 for(int i=0; i<x; i++){ //on regarde les sommets d'avant
 if(adj[x][i] && (couleur1[i]==c)) //si i est adjacent à x et a la couleur c
 return false;
 }
 return true;
}

//colorie le graphe avec au plus k couleurs, récursif
void colorRR(int x, int k){ 

 if(x==n){ //cas de base, qd tous les sommets sont coloriés
 cout << "Coloration en " << k << " couleurs trouvee" << endl;
 for(int i=0;i<n;i++){
 cout << "couleur de " << i << " : " << couleur1[i] << endl; //int z;cin >> z;
 }
 trouve=true;
 }
 else{
 for(int c=1; c<=k; c++){ //pour chaque couleur de 1 à k
 if(convient(x,c)) {
 couleur1[x]=c;
 colorRR(x+1,k); //on passe au sommet suivant
 if(trouve) 
 return;
 }
 }
 }
}

//trouve une coloration du graphe avec k couleurs
void colorExact(int k){
 for(int i=0; i<n; i++){
 couleur1[i]=0;
 }
 colorRR(0,k);
 if(!trouve) 
 cout << "Pas de coloration en " << k <<" couleurs" << endl; 

}

//exo2
int nbChromatique() {
 int k = 1;
 while(true) { 
 trouve = false;
 colorExact(k);
 if(trouve){
 return k;
 }
 k++;
 }
}

//exo3
bool convient2(int x, int c){
 for(int i=0; i<x; i++){ //on regarde les sommets d'avant
 if(adj[x][i] && (couleur2[i]==c)) //si i est adjacent à x et a la couleur c
 return false;
 }
 return true;
}

int ColorGlouton() {

 for(int i=0; i<n; i++){
 couleur2[i] = 0;
 }

 int coul=1;

 for(int x=0; x<n; x++){
 int couleurAttribuee = 1;

 //cherche la plus petite couleur valide
 while(!convient2(x, couleurAttribuee)){
 couleurAttribuee++;
 }
 couleur2[x] = couleurAttribuee;

 //met à jour le nombre maximum de couleurs utilisées
 if(couleurAttribuee > coul){
 coul = couleurAttribuee;
 }
 }

 return coul;
}

//exo4
bool convient3(int x, int c){
 for(int i=0; i<n; i++){ //on regarde tous les sommets
 if(adj[x][i] && (couleur3[i]==c)) //si i est adjacent à x et a la couleur c
 return false;
 }
 return true;
}

int choisir_sommet(int DSAT[], bool couleur3_estColorier[]){
 int sommet = 0; 

 int DSATMax = -1;
 bool conflit = false; //pour résoudre égalités

 //on parcourt les sommets non coloriés
 for(int x = 0; x < n; x++){
 if(!couleur3_estColorier[x]){
 if(DSAT[x]>DSATMax){ //on cherche le sommet avec la saturation la plus élevé
 DSATMax = DSAT[x];
 sommet = x;
 conflit = false;
 }else if(DSAT[x] == DSATMax){
 conflit = true;
 }
 }
 }

 //si plusieurs sommets ont la même saturation maximale
 if(conflit){
 int degreMax = -1;
 for(int x = 0; x < n; x++){
 if(!couleur3_estColorier[x] && DSAT[x] == DSATMax){
 int currentDegre = 0;
 for(int y = 0; y < n; y++){
 if(x!=y && adj[x][y]==1){
 currentDegre+=1;
 }
 }
 if(currentDegre > degreMax){
 degreMax = currentDegre;
 sommet = x;
 }
 }
 }
 }

 return sommet;
}

int DSATUR() {
 int couleurMax = -1;

 int DSAT[n]; // Tableau du degré de saturation
 bool couleur3_estColorier[n];

 // Initialisation des structures
 for(int x = 0; x < n; x++) {
 couleur3_estColorier[x] = false;
 DSAT[x] = 0;
 couleur3[x] = -1; // Aucun sommet n'a de couleur au début
 }

 int cmpt_sommet_colorier = 0;

 while(cmpt_sommet_colorier < n) {
 // Choisir le sommet à colorier
 int sommet = choisir_sommet(DSAT, couleur3_estColorier);

 // Trouver la plus petite couleur disponible
 bool couleurEstUtiliser[n] = {false}; // Initialisation à false

 for(int y = 0; y < n; y++) {
 if(adj[sommet][y] == 1 && couleur3_estColorier[y]) {
 couleurEstUtiliser[couleur3[y]] = true;
 }
 } 

 // Chercher la plus petite couleur non utilisée
 int couleur = 0;
 while(couleurEstUtiliser[couleur]) {
 couleur++;
 }

 // Assigner la couleur
 couleur3[sommet] = couleur;
 couleur3_estColorier[sommet] = true;

 // Mise à jour du nombre maximum de couleurs utilisées
 if (couleur > couleurMax) {
 couleurMax = couleur;
 }

 // Mise à jour du degré de saturation des voisins
 for(int y = 0; y < n; y++) {
 if(adj[sommet][y] == 1 && !couleur3_estColorier[y]) {
 // Vérifier si la couleur ajoutée est une nouvelle couleur pour ce voisin
 bool nouvelleCouleur = true;
 for(int z = 0; z < n; z++) {
 if(adj[y][z] == 1 && couleur3[z] == couleur) {
 nouvelleCouleur = false;
 break;
 }
 }
 if (nouvelleCouleur) {
 DSAT[y]++; // Augmenter le degré de saturation seulement si c'est une nouvelle couleur
 }
 }
 }

 cmpt_sommet_colorier++;
 }

 return couleurMax + 1; // Retourner le nombre total de couleurs utilisées
}

int simul(int m) {
 int totalExact = 0;
 int totalDSATUR = 0;

 for (int i = 0; i < m; i++) {
 generegraphe(n, p);

 //résolution avec l'algorithme exact (nbChromatique)
 int exact = nbChromatique();
 totalExact += exact;

 //résolution avec DSATUR
 int dsatur = DSATUR();
 totalDSATUR += dsatur;

 cout << "Graphe " << (i + 1) << " : Exact = " << exact << ", DSATUR = " << dsatur << endl;
 }

 // Calcul des moyennes
 double moyExact = (double)totalExact / m;
 double moyDSATUR = (double)totalDSATUR / m;

 cout << "Moyenne Exact : " << moyExact << endl;
 cout << "Moyenne DSATUR : " << moyDSATUR << endl;

 return (totalDSATUR - totalExact);
}

int main() {
 
 srand(time(NULL));

 cout << "Entrez la probabilité d'arête (0-100) : "; cin >> p;

 generegraphe(n, p);
 afficherGraphe(n);
/*
 int chrom = nbChromatique();
 cout << "Nombre de chromatiques : " << chrom <<endl;


 int glt=ColorGlouton();
 cout << "Nombre de couleurs algo glouton : " << glt << endl;

 int dsat=DSATUR();
 cout << "Nombre de couleurs algo DSATUR : " << dsat << endl;
*/
 int sim=simul(5);
 cout << "Différences entre 2 méthodes " << sim << endl;

 return 0;
}