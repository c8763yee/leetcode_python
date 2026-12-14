#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define GRAPH_DEFINE(Weight, Name)                                             \
    struct Name##_edge {                                                       \
        int to;                                                                \
        Weight weight;                                                         \
        int next;                                                              \
    };                                                                         \
                                                                               \
    struct Name {                                                              \
        int *head;                                                             \
        struct Name##_edge *edges;                                             \
        int vertex_count;                                                      \
        int edge_capacity;                                                     \
        int edge_count;                                                        \
    };                                                                         \
                                                                               \
    void Name##_free(struct Name *graph) {                                     \
        if (graph) {                                                           \
            free(graph->head);                                                 \
            free(graph->edges);                                                \
            free(graph);                                                       \
        }                                                                      \
    }                                                                          \
                                                                               \
    struct Name *Name##_init(int vertex_count, int edge_capacity) {            \
        if (vertex_count < 0 || edge_capacity < 0 ||                           \
            (uintmax_t)vertex_count > SIZE_MAX / sizeof(int) ||                \
            (uintmax_t)edge_capacity > SIZE_MAX / sizeof(struct Name##_edge))  \
            return NULL;                                                       \
                                                                               \
        struct Name *graph = malloc(sizeof(*graph));                           \
        if (!graph)                                                            \
            return NULL;                                                       \
                                                                               \
        *graph = (struct Name){                                                \
            .vertex_count = vertex_count,                                      \
            .edge_capacity = edge_capacity,                                    \
        };                                                                     \
        if (vertex_count > 0) {                                                \
            graph->head = malloc((size_t)vertex_count * sizeof(*graph->head)); \
            if (!graph->head) {                                                \
                Name##_free(graph);                                            \
                return NULL;                                                   \
            }                                                                  \
            for (int i = 0; i < vertex_count; i++)                             \
                graph->head[i] = -1;                                           \
        }                                                                      \
        if (edge_capacity > 0) {                                               \
            graph->edges =                                                     \
                malloc((size_t)edge_capacity * sizeof(*graph->edges));         \
            if (!graph->edges) {                                               \
                Name##_free(graph);                                            \
                return NULL;                                                   \
            }                                                                  \
        }                                                                      \
        return graph;                                                          \
    }                                                                          \
                                                                               \
    static void Name##_append_edge(struct Name *graph, int from, int to,       \
                                   Weight weight) {                            \
        int index = graph->edge_count++;                                       \
        graph->edges[index] = (struct Name##_edge){                            \
            .to = to, .weight = weight, .next = graph->head[from]};            \
        graph->head[from] = index;                                             \
    }                                                                          \
                                                                               \
    /* An undirected edge uses two slots, including when from == to. */        \
    bool Name##_add_edge(struct Name *graph, int from, int to, Weight weight,  \
                         bool directed) {                                      \
        if (from < 0 || from >= graph->vertex_count ||                         \
            to < 0 || to >= graph->vertex_count) {                             \
            return false;                                                      \
        }                                                                      \
                                                                               \
        int slots = directed ? 1 : 2;                                          \
        if (graph->edge_capacity - graph->edge_count < slots)                  \
            return false;                                                      \
                                                                               \
        Name##_append_edge(graph, from, to, weight);                           \
        if (!directed)                                                         \
            Name##_append_edge(graph, to, from, weight);                       \
                                                                               \
        return true;                                                           \
    }                                                                          \
                                                                               \
    /* Distance counts edges. The caller frees the returned array. */          \
    int *Name##_bfs(const struct Name *graph, int start) {                     \
        if (start < 0 || start >= graph->vertex_count)                         \
            return NULL;                                                       \
                                                                               \
        size_t bytes = (size_t)graph->vertex_count * sizeof(int);              \
        int *distance = malloc(bytes);                                         \
        if (!distance)                                                         \
            return NULL;                                                       \
                                                                               \
        int *queue = malloc(bytes);                                            \
        if (!queue) {                                                          \
            free(distance);                                                    \
            return NULL;                                                       \
        }                                                                      \
                                                                               \
        for (int i = 0; i < graph->vertex_count; i++)                          \
            distance[i] = -1;                                                  \
                                                                               \
        int front = 0;                                                         \
        int back = 0;                                                          \
        distance[start] = 0;                                                   \
        queue[back++] = start;                                                 \
                                                                               \
        while (front < back) {                                                 \
            int from = queue[front++];                                         \
                                                                               \
            for (int edge = graph->head[from]; edge != -1;                     \
                 edge = graph->edges[edge].next) {                             \
                int to = graph->edges[edge].to;                                \
                if (distance[to] != -1)                                        \
                    continue;                                                  \
                                                                               \
                distance[to] = distance[from] + 1;                             \
                queue[back++] = to;                                            \
            }                                                                  \
        }                                                                      \
        free(queue);                                                           \
        return distance;                                                       \
    }

#ifndef GRAPH_NO_DEFAULT
GRAPH_DEFINE(int, Graph)
#endif
