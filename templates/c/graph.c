#include <stdbool.h>

typedef struct {
    int to;
    int weight;
    int next;
} GraphEdge;

typedef struct {
    int *head;
    GraphEdge *edges;
    int vertex_count;
    int edge_capacity;
    int edge_count;
} Graph;

Graph graph_init(int *head, int vertex_count, GraphEdge *edges, int edge_capacity) {
    for (int i = 0; i < vertex_count; i++)
        head[i] = -1;

    return (Graph){
        .head = head,
        .edges = edges,
        .vertex_count = vertex_count,
        .edge_capacity = edge_capacity,
    };
}

static void graph_append_edge(Graph *graph, int from, int to, int weight) {
    int index = graph->edge_count++;
    graph->edges[index] =
        (GraphEdge){.to = to, .weight = weight, .next = graph->head[from]};
    graph->head[from] = index;
}

/* An undirected edge uses two slots, including when from == to. */
bool graph_add_edge(Graph *graph, int from, int to, int weight, bool directed) {
    if (from < 0 || from >= graph->vertex_count ||
        to < 0 || to >= graph->vertex_count) {
        return false;
    }

    int slots = directed ? 1 : 2;
    if (graph->edge_capacity - graph->edge_count < slots)
        return false;

    graph_append_edge(graph, from, to, weight);
    if (!directed)
        graph_append_edge(graph, to, from, weight);

    return true;
}

/* Both buffers have vertex_count elements. Distance counts edges. */
bool graph_bfs(const Graph *graph, int start, int *distance, int *queue) {
    if (start < 0 || start >= graph->vertex_count)
        return false;

    for (int i = 0; i < graph->vertex_count; i++)
        distance[i] = -1;

    int front = 0;
    int back = 0;
    distance[start] = 0;
    queue[back++] = start;

    while (front < back) {
        int from = queue[front++];

        for (int edge = graph->head[from]; edge != -1; edge = graph->edges[edge].next) {
            int to = graph->edges[edge].to;
            if (distance[to] != -1)
                continue;

            distance[to] = distance[from] + 1;
            queue[back++] = to;
        }
    }
    return true;
}
