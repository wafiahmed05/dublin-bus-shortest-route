
#ifndef T3_H_
#define T3_H_
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_STRING_SIZE 200
#define INF INT_MAX

typedef struct Graph {
  int num_vertices;
  int* visited_nodes;
  int** adjMatrix;
} Graph;

typedef struct Stop {
  int stop_id;
  char name[MAX_STRING_SIZE];
  double longitude, latitude;
} Stop;

int load_edges(char* fname);  // loads the edges from the CSV file of name fname
int load_vertices(
    char* fname);  // loads the vertices from the CSV file of name fname
void shortest_path(int startNode,
                   int endNode);  // prints the shortest path between startNode
                                  // and endNode, if there is any
void free_memory(void);           // frees any memory that was used

// prints the shortest path between startNode and endNode, if there is any
void shortest_path(int startNode, int endNode);
void create_graph();  // creates a graph with num_nodes nodes, assuming nodes
                      // are stored in alphabetical order (A, B, C..)
void add_edge(
    Graph* g,
    int from,
    int to,
    int weight);  // adds an undirected weighted edge between from and to

void dijkstra(
    Graph* g,
    int origin,
    int destination);  // implements the dijkstra algorithm and prints the
                       // order in which the nodes are made permament, and
                       // the length of the shortest path between the
                       // origin node and all the other nodes
void delete_graph(Graph* g);
int min_distance(Graph* g, int distance[]);
int next_field(FILE* csv, char* buffer, int max_len, int* is_quote);
#endif