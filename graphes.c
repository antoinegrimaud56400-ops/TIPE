#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//===========================STRUCTURES=========================
// 1. Listes d'adjacence
typedef struct sLink link;

typedef struct sNode {
  // sommets du graphe
  char tag[3]; // nom
  int id;
  float val;          // valeur
  float dx;           // equation lv
  float a;            // coeff alpha
  float g;            // coeff gamma
  struct sNode *next; // voisins liste d'adjacence
  link *links;        // proies
} node;

typedef struct sLink {
  // structure pour les listes d'adjacence
  struct sLink *next;
  node *n;         // animal concerné
  int weight_pred; // coeff delta dans la relation proie-pred
  int weight_prey; // coeff beta
} link;

typedef node *graph; // graphe

//========VALEURS==============
const int nb_gen = 10;
const int nb_animaux = 5;
//=================FONCTIONS GRAPHE==================

void print_graph(graph *g);
void update_tab(graph *g, float *tab);
void graph_data(graph *g, float *tab);
float **lk_simulation(graph *g, int n);
float **tab2D_init(int i, int j);

graph *graphInit() {
  // initialises graph
  graph *g = malloc(sizeof(graph));
  return g;
}

int taille(graph *g) {
  // return the number of nodes in the graph
  node *temp = *g;
  int cpt = 0;
  while (temp != NULL) {
    cpt++;
    temp = temp->next;
  }
  return cpt;
}

link *initLink(node *n, float v1, float v2) {
  // initialises a link
  link *l = malloc(sizeof(link));
  l->n = n;
  l->next = NULL;
  l->weight_pred = v1;
  l->weight_prey = v2;
  return l;
}

graph *addArc(graph *g, int a, int b, float v1, float v2) {
  // adds an arc between node tagged a and node tagged b.
  node *temp = *g;
  node *node1 = NULL;
  node *node2 = NULL;
  while (temp != NULL && (node1 == NULL || node2 == NULL)) {
    // parcours du graphe entier
    if (temp->id == a) {
      node1 = temp;
    } else if (temp->id == b) {
      node2 = temp;
    }
    temp = temp->next;
  }

  if (node1 != NULL && node2 != NULL) {
    // si les 2 noeuds sont présents
    // Disjonction de cas : vide ou pas

    if (node1->links == NULL) {
      node1->links = initLink(node2, v1, v2);
    } else {
      link *l = initLink(node2, v1, v2);
      l->next = node1->links;
      node1->links = l;
    }
    printf("\u2705");
  } else {
    printf("\u274C");
  }
  return g;
}

node *nodeInit(char tag[3], int id, float a, float g, float val) {
  node *n = malloc(sizeof(node));
  n->a = a;
  n->g = g;
  n->id = id;
  n->val = val;
  strcpy(n->tag, tag);
  n->next = NULL;
  n->links = NULL;
  return n;
}

void addNode(char tag[3], int tag_nb, float a, float g, float val, graph *gr) {
  // add node n to graph g
  node *n = nodeInit(tag, tag_nb, a, g, val);
  if (*gr == NULL) {
    *gr = n;
  }

  else {
    node *temp = *gr;
    while (temp->next != NULL) {
      temp = temp->next;
    }
    temp->next = n;
  }
}

//============lotka-volterra IMPLEMENTATION==========================
void lotka_volterra(graph *g) {
  // applies the lotka-volterra algorithm to all animals in graph
  // by calculating all dx/dt for the equations
  node *temp = *g;
  while (temp != NULL) {
    link *l = temp->links;
    while (l != NULL) {
      temp->dx = temp->dx + (l->weight_pred) * (l->n->val);   // modif animal
      l->n->val = l->n->val - (l->weight_prey) * (temp->val); // modif proie
      l = l->next;
    }
    temp = temp->next;
  }
  temp = *g;
  while (temp != NULL) {
    temp->dx = (temp->val) *
               (temp->dx - temp->g + temp->a); // add natural death + factor x
    if (temp->val + temp->dx <= 0) {
      temp->val = 0;
    } else {
      temp->val = temp->val + temp->dx;
    }
    temp->dx = 0;
    temp = temp->next;
  }
}

float **lk_simulation(graph *g, int n) {
  float **tab = tab2D_init(nb_animaux, n + 1);
  for (int i = 0; i <= n; i++) {
    lotka_volterra(g);
    update_tab(g, tab[i]);
  }
  return tab;
}

//====================OUTPUT=========================

void update_tab(graph *g, float *tab) {
  // ajoute les valeurs à une génération donnée
  int j = 0;
  node *temp = *g;
  while (temp != NULL) {
    tab[j] = temp->val;
    j++;
    temp = temp->next;
  }
}
void print_graph(graph *g) {
  // affiche le graphe : pour chaque noeud, donne la population
  int j = 0;
  if (*g == NULL) {
    printf("Graphe vide.");
  } else {
    node *temp = *g;
    while (temp != NULL) {
      printf("%s - val = %.2f \n", temp->tag, temp->val);
      j++;
      temp = temp->next;
    }
  }
}

float **tab2D_init(int i, int j) {
  float **tab2D = malloc(j * sizeof(float *));
  for (int k = 0; k < j; k++) {
    tab2D[k] = malloc(i * sizeof(float));
  }
  return tab2D;
}

void print_tab2D(float **tab, int n, int p) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < p; j++) {
      printf("[%.1f]", tab[i][j]);
    }
    printf("\n");
  }
}

void print_node(node *n) {
  // affiche la liste des proies de l'animal n
  // fonctionne
  link *l = n->links;
  printf("Proies de l'animal %s : \n", n->tag);
  while (l != NULL) {
    printf("- %s \n", l->n->tag);
    l = l->next;
  }
  printf("----\n");
  return;
}

graph *initialisation_exemple() {
  graph *c = graphInit();
  float *tab = malloc(nb_animaux * sizeof(float));
  addNode("PLA", 1, 0.1, 0., 1000, c);
  addNode("LAP", 2, 0.2, 0.1, 50, c);
  addNode("REN", 3, 0.2, 0.1, 50, c);
  addNode("LOU", 4, 0., 0.4, 5, c);
  addNode("AIG", 5, 0., 0.35, 3, c);
  addArc(c, 2, 1, 0.01, 0.005);
  addArc(c, 3, 2, 0.02, 0.01);
  addArc(c, 4, 2, 0.015, 0.008);
  addArc(c, 4, 3, 0.01, 0.005);
  addArc(c, 5, 2, 0.012, 0.006);
  addArc(c, 5, 3, 0.008, 0.004);
  printf("\n");
  return c;
}

float **lk_adapte(int n) {
  // permet de tout faire en un, pour le programme python
  graph *c = initialisation_exemple();
  return lk_simulation(c, n);
}

int main() {
  float **essai = lk_adapte(nb_gen);
  print_tab2D(essai, nb_gen + 1, nb_animaux);
}
