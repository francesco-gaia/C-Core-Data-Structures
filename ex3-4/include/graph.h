/**
 *@file graph.h
 *
 *@brief Header file for a sparse graph implementation.
 *
 *This file contains the functions necessary to create and manage a sparse graph.
 *The sparse graph can be filled with generic data, both for nodes and labels.
 *This implementation uses hash tables to manage the graph.
 *It is optimized for sparse graphs, providing optimal time complexities. Using this header file for non-sparse graphs may result in higher time complexities.
 *The definition of the `Edge` struct is available for users to retrieve edge information.
 *
 *@warning The files `hash_table.c` and `hash_table.h` must be present for this implementation to work.
 *
 *@see hash_table.h, graph.c
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 */

#ifndef GRAPH_H
#define GRAPH_H

#include "../ex3/include/hash_table.h"

/**
 *@struct Graph
 *@brief Structure used to represent a graph.
 */
typedef struct graph *Graph;

/**
 *@struct Edge
 *@brief Structure used to store and display edge information.
 *
 *This struct allows users to retrieve edge details.
 */
typedef struct edge {
   void* source; ///< Pointer to the source node.
   void* dest;   ///< Pointer to the destination node.
   void* label;  ///< Label of the edge. NULL if the graph is not labeled.
} Edge;

/**
 *@brief Creates a new graph.
 *
 *This function creates and initializes a new graph, allocating the necessary memory.
 *The time complexity is O(1).
 *
 *@param labeled Indicates if the graph is labeled (1) or unlabeled (0).
 *@param directed Indicates if the graph is directed (1) or undirected (0).
 *@param compare Pointer to a function that compares two nodes. It must return 1 if the nodes are equal, 0 otherwise.
 *@param hash Pointer to a hashing function.
 *@return Pointer to the new graph, or NULL if parameters are incorrect or memory allocation fails.
 */
Graph graph_create(int labeled, int directed,
                   int (*compare)(const void*, const void*),
                   unsigned long (*hash)(const void*));

/**
 *@brief Checks if the graph is directed.
 *
 *The time complexity of this function is O(1).
 *
 *@param gr Pointer to an existing graph.
 *@return -1 if gr is NULL, 0 if the graph is undirected, 1 if the graph is directed.
 */
int graph_is_directed(const Graph gr);

/**
 *@brief Checks if the graph is labeled.
 *
 *The time complexity of this function is O(1).
 *
 *@param gr Pointer to an existing graph.
 *@return -1 if gr is NULL, 0 if the graph is unlabeled, 1 if the graph is labeled.
 */
int graph_is_labelled(const Graph gr);

/**
 *@brief Adds a node to an existing graph.
 *
 *The time complexity is O(1).
 *
 *@param gr Pointer to an existing graph.
 *@param node Pointer to the node to be inserted.
 *@return 0 if insertion fails, 1 if insertion succeeds.
 */
int graph_add_node(Graph gr, const void* node);

/**
 *@brief Adds an edge to an existing graph.
 *
 *This function inserts an edge into the graph.
 *With a deterministic hash function and/or a sparse graph, the time complexity is O(1); otherwise, it is O(E), where E is the number of edges starting from `node1`.
 *In the case of an undirected graph, the reverse edge is also inserted (e.g., A->B implies B->A).
 *
 *@param gr Pointer to an existing graph.
 *@param node1 Pointer to the first node, representing the start of the edge.
 *@param node2 Pointer to the second node, representing the destination of the edge.
 *@param label The label of the edge. If the graph is not labeled, this parameter is ignored.
 *@return 0 if insertion fails, 1 if insertion is successful.
 *
 *@note If the graph is labeled, `label` cannot be NULL.
 */
int graph_add_edge(Graph gr, const void* node1, const void* node2, const void* label);

/**
 *@brief Checks if a node is in the graph.
 *
 *The time complexity is O(1).
 *
 *@param gr Pointer to an existing graph.
 *@param node Pointer to the node to be searched.
 *@return 0 if the node is not present, 1 if the node is present.
 */
int graph_contains_node(const Graph gr, const void* node);

/**
 *@brief Checks if an edge is present in the graph.
 *
 *The time complexity is O(1) for a sparse graph, otherwise O(E), where E is the number of edges starting from `node1`.
 *
 *@param gr Pointer to an existing graph.
 *@param node1 Pointer to the first node, representing the start of the edge.
 *@param node2 Pointer to the second node, representing the destination of the edge.
 *@return 0 if the edge is not present, 1 if the edge is present.
 */
int graph_contains_edge(const Graph gr, const void* node1, const void* node2);

/**
 *@brief Removes a node from the graph.
 *
 *This function removes the node and all edges connected to it.
 *The time complexity is O(N), where N is the number of edges associated with the node.
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node to be removed.
 *@return 0 if removal fails, 1 otherwise.
 */
int graph_remove_node(Graph gr, const void* node);

/**
 *@brief Removes an edge from the graph.
 *
 *If the graph is undirected, the reverse edge is also removed.
 *The time complexity is O(1) for a sparse graph, otherwise O(E), where E is the number of edges starting from `node1`.
 *
 *@param gr Pointer to the graph.
 *@param node1 Pointer to the starting point of the edge.
 *@param node2 Pointer to the ending point of the edge.
 *@return 0 if removal fails, 1 otherwise.
 */
int graph_remove_edge(Graph gr, const void* node1, const void* node2);

/**
 *@brief Returns the number of nodes in the graph.
 *
 *The time complexity is O(1).
 *
 *@param gr Pointer to the graph.
 *@return The number of nodes.
 *
 *@note If `gr` is NULL, returns 0.
 */
int graph_num_nodes(const Graph gr);

/**
 *@brief Returns the number of edges in the graph.
 *
 *If the graph is undirected, each edge is counted only once.
 *The time complexity is O(1).
 *
 *@param gr Pointer to the graph.
 *@return The number of edges.
 *
 *@note If `gr` is NULL, returns 0.
 */
int graph_num_edges(const Graph gr);

/**
 *@brief Returns the nodes in the graph.
 *
 *The time complexity is O(N).
 *
 *@param gr Pointer to the graph.
 *@return An array of pointers to nodes, or NULL in case of an error.
 */
void** graph_get_nodes(const Graph gr);

/**
 *@brief Returns the edges in the graph.
 *
 *Edge information is returned in the `Edge` struct.
 *The time complexity is O(N).
 *
 *@param gr Pointer to the graph.
 *@return An array of pointers to `Edge` elements, or NULL in case of an error.
 */
Edge** graph_get_edges(const Graph gr);

/**
 *@brief Returns the neighbors of a given node.
 *
 *The time complexity is O(1) for a sparse graph, otherwise O(E), where E is the number of neighbors of `node`.
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node.
 *@return An array of pointers to the neighbors, or NULL in case of an error.
 */
void** graph_get_neighbours(const Graph gr, const void* node);

/**
 *@brief Returns the number of neighbors of a given node.
 *
 *The time complexity is O(1).
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node.
 *@return The number of neighbors.
 */
int graph_num_neighbours(const Graph gr, const void* node);

/**
 *@brief Returns the label of an existing edge.
 *
 *The time complexity is O(1) for a sparse graph, otherwise O(E), where E is the number of edges in the adjacency list of `node1`.
 *
 *@param gr Pointer to the graph.
 *@param node1 Pointer to the starting node of the edge.
 *@param node2 Pointer to the destination node of the edge.
 *@return A pointer to the edge label, or NULL in case of an error.
 */
void* graph_get_label(const Graph gr, const void* node1, const void* node2);

/**
 *@brief Frees the graph.
 *
 *This function deallocates the entire graph.
 *The node pointers themselves are NOT freed.
 *The time complexity is O(N + E), where N is the number of nodes and E is the number of edges.
 *
 *@param gr Pointer to the graph.
 *
 *
 */
void graph_free(Graph gr);

#endif /* GRAPH_H */
