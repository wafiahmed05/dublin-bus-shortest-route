#include "t3.h"

Graph* bus_graph;
Stop* stops[9999];
int node_count;
int edge_count;
int max_stop_id;

// prints the shortest path between startNode and endNode, if there is any
void shortest_path(int startNode, int endNode) {
  printf("No nodes: %d\n", node_count);
  printf("No edges: %d\n", edge_count);
  dijkstra(bus_graph, startNode, endNode);
}

void create_graph() {
  bus_graph = (Graph*)malloc(sizeof(Graph));
  if (bus_graph == NULL)
    printf("Error: Memory allocation failed.\n");
  bus_graph->visited_nodes = (int*)malloc(max_stop_id * sizeof(int));

  // Allocate memory for adjacency matrix (2D array)
  bus_graph->adjMatrix = (int**)malloc(max_stop_id * sizeof(int*));
  for (int i = 0; i < max_stop_id; i++) {
    bus_graph->adjMatrix[i] = (int*)malloc(max_stop_id * sizeof(int));
  }
  bus_graph->num_vertices = node_count;
  for (int i = 0; i < node_count; i++) {
    for (int j = 0; j < node_count; j++) {
      bus_graph->adjMatrix[i][j] = 0;
    }
    bus_graph->visited_nodes[i] = 0;
  }
}
// loads the edges from the CSV file of name fname
int load_edges(char* fname) {
  edge_count = 0;
  FILE* f;
  char buf[MAX_STRING_SIZE];
  int is_quote = 0;
  for (int n = 0; n <= MAX_STRING_SIZE; n++)  // initialising record
    buf[n] = '\0';
  // boiler plate code to ensure we can open the file
  f = fopen(fname, "r");
  if (!f) {
    printf("Unable to open %s\n", fname);
    return 0;
  }
  char c = fgetc(f);
  while (c != '\n')  // skip first line
    c = fgetc(f);
  int k = 0;
  int func_no = 10;
  int v_1, v_2, weight;
  while (func_no != 0) {  // EOF IS NOT REACHED
    func_no = next_field(f, buf, MAX_STRING_SIZE, &is_quote);
    if (func_no == 3) {
      buf[0] = ' ';
      buf[1] = '\0';
      c = fgetc(f);
    }
    switch (k) {
      case 0:  // vertex 1
        v_1 = atoi(buf);
        break;
      case 1:  // vertex 2
        v_2 = atoi(buf);
        break;
      case 2:  // weight
        weight = atoi(buf);
        add_edge(bus_graph, v_1, v_2, weight);
        break;
    }
    k = (k + 1) % 3;
    memset(buf, '\0', strlen(buf));  // clear buffer for next string
  }

  printf("\nFile %s loaded\n", fname);
  fclose(f);
  return 1;
}
// loads the vertices from the CSV file of name fname
int load_vertices(char* fname) {
  max_stop_id = -1;
  FILE* f;
  char buf[MAX_STRING_SIZE];
  int is_quote = 0;
  node_count = 0;
  for (int n = 0; n <= MAX_STRING_SIZE; n++)  // initialising record
    buf[n] = '\0';
  // boiler plate code to ensure we can open the file
  f = fopen(fname, "r");
  if (!f) {
    printf("Unable to open %s\n", fname);
    return 0;
  }
  char c = fgetc(f);
  while (c != '\n')  // skip first line
    c = fgetc(f);
  int k = 0;
  int func_no = 10;
  while (func_no != 0) {  // EOF IS NOT REACHED
    func_no = next_field(f, buf, MAX_STRING_SIZE, &is_quote);
    if (func_no == 3) {
      buf[0] = ' ';
      buf[1] = '\0';
      c = fgetc(f);
    }
    switch (k) {
      case 0:  // stop id
        Stop* new_stop = (struct Stop*)malloc(sizeof(struct Stop));
        new_stop->stop_id = atoi(buf);
        stops[new_stop->stop_id] = new_stop;
        if (new_stop->stop_id > max_stop_id) // keep track of max stop id
          max_stop_id = new_stop->stop_id;
        break;
      case 1:  // name id
        strcpy(new_stop->name, buf);
        break;
      case 2:  // latitude
        new_stop->latitude = atof(buf);
        break;
      case 3:  // longitude
        new_stop->longitude = atof(buf);
        node_count++;
        break;
    }
    k = (k + 1) % 4;
    memset(buf, '\0', strlen(buf));  // clear buffer for next string
  }
  max_stop_id++;
  create_graph();
  printf("\nFile %s loaded", fname);
  fclose(f);
  return 1;
}

// frees any memory that was used
void free_memory(void) {
  for (int i = 0; i < max_stop_id; i++) {
    free(bus_graph->adjMatrix[i]);
  }
  free(bus_graph->adjMatrix);
  free(bus_graph->visited_nodes);
  free(bus_graph);
  for (int i = 0; i < max_stop_id; i++) {
    free(stops[i]);  
    stops[i] = NULL;
  }
}

void add_edge(Graph* g, int from, int to, int weight) {
  g->adjMatrix[from][to] = weight;
  g->adjMatrix[to][from] = weight;
  edge_count++;
}

// adds next field to buffer
int next_field(FILE* csv, char* buffer, int max_len, int* is_quote) {
  for (int i = 0; i < max_len; i++) {  // used to iterate over buffer
    char c = fgetc(csv);
    if (feof(csv)) {
      return 0;
    }
    if (c == '"') {
      *is_quote = !*is_quote;
      c = fgetc(csv);  // move file pointer along one
      if (c == '"') {  // "" has been read in
        *is_quote = !*is_quote;
        return 3;
      }
    }
    if (c == ',' && !*is_quote)
      return 1;
    if (c == '\n')
      return 2;
    buffer[i] = c;
  }
}

// finds vertex with min distance value
int min_distance(Graph* g, int distance[]) {
  int min = INF, min_index = -1;
  for (int i = 0; i < max_stop_id; i++) {
    if (g->visited_nodes[i] == 0 && distance[i] < min) {
      min = distance[i];
      min_index = i;
    }
  }
  return min_index;
}
// implements the dijkstra algorithm and prints the order in which the nodes are
// made permament, and the length of the shortest path between the origin node
// and all the other nodes
void dijkstra(Graph* g, int origin, int destination) {
  int distance[max_stop_id];  // array that holds distance of node from origin
  int previous[max_stop_id];  // store the shortest path
  for (int i = 0; i < max_stop_id; i++) {
    distance[i] = INF;
    g->visited_nodes[i] = 0;
    previous[i] = -1;
  }
  distance[origin] = 0;
  // find shortest path from origin to all vertices
  for (int c = 0; c < max_stop_id; c++) {
    int min_dist = min_distance(g, distance);
    if (min_dist == -1) {
      printf("No path exists between node %d and node %d.\n", origin,
             destination);
      return;
    }
    g->visited_nodes[min_dist] = 1;
    if (min_dist == destination)
      break;

    // update distance if:
    // 1. there is an edge from min dist to adjacent
    // 2. adjacent hasnt been visited yet
    // 3. new distance < old distance
    for (int adj = 0; adj < g->num_vertices; adj++) {
      if (g->adjMatrix[min_dist][adj] != 0 && g->visited_nodes[adj] != 1 &&
          distance[min_dist] + g->adjMatrix[min_dist][adj] < distance[adj]) {
        distance[adj] = distance[min_dist] + g->adjMatrix[min_dist][adj];
        previous[adj] = min_dist;
      }
    }
  }
  int path[max_stop_id], path_index = 0;
  for (int i = destination; i != -1; i = previous[i]) {
    path_index++;
    path[path_index] = i;
  }
  for (int j = path_index - 1; j >= 0; j--) {
    printf("%-5d %-30s %-10f %-10f\n", stops[path[j]]->stop_id,
           stops[path[j]]->name, stops[path[j]]->latitude,
           stops[path[j]]->longitude);
    if (path[j] == destination)
      break;
  }
}
