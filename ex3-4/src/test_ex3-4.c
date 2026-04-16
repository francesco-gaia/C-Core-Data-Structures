/**
 *@file test_ex3-4.c
 *
 *@brief  This file serves as an automated test to verify if the library `hash_table_graph.h` works as intended.
 *
 *This file includes:
 *- Test functions for `graph_create()`, 'graph_is_directed()', 'graph_is_labelled()', 'graph_is_directed()'.
 *- Test functions for `graph_add_edge()`, 'graph_add_node()', 'graph_contains_edge()', 'graph_contains_node()', 'graph_get_label()'.
 *- Test functions for `graph_get_nodes()`, 'graph_num_nodes()'.
 *- Test functions for `graph_get_neighbours()`, 'graph_num_neighbours()'.
 *- Test functions for `graph_remove_edge()`, 'graph_remove_node()', 'graph_contains_edge()', 'graph_contains_node()'.
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *
 *@note To compile the program, use `make all` or `make makeTest` in the `ex3-4/` directory.
 *
 *@see graph.h, graph.c
 */
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"

int equals(const void* n1, const void* n2);
unsigned long hash_int(const void* a);
void test_create_graph(Graph g1);
void test_graph_add_node_and_edge(Graph g1, int* n1, int* n2);
void test_graph_get_nodes_and_num(Graph g1, int* n1, int* n2);
void test_graph_get_neighbours_and_num(Graph g1, int* n1, int* n2);
void test_graph_remove_node_and_edges(Graph g1, int* n1, int* n2);
/**
 *@brief Main test suite
 *
 *The main function calls the test functions.
 */
int main(void) {
    Graph graph = graph_create(1, 1, equals, hash_int);
    assert(graph != NULL);
    int n1=1, n2=2;
    test_create_graph(graph);
    test_graph_add_node_and_edge(graph, &n1, &n2);
    test_graph_get_nodes_and_num(graph, &n1, &n2);
    test_graph_get_neighbours_and_num(graph, &n1, &n2);
    test_graph_remove_node_and_edges(graph, &n1, &n2);
    graph_free(graph);
    return 0;
}
/**
 *@brief Compares two pointers
 *
 *This function compares two nodes.
 *
 *@param n1 Pointer to the first node.
 *@param n2 Pointer to the second node.
 *@return An integer value indicating whether the nodes are equal.
 *
 */
int equals(const void* n1, const void* n2) {
    return n1 == n2 ? 1 : 0;
}
/**
 *@brief Computes a hash value
 *
 *This function returns a hash value for a given key.
 *
 *@param a Pointer to the key.
 *@return The computed hash value.
 *
 */
unsigned long hash_int(const void* a) {
    return *(int*)a;
}
/**
 *@brief Tests the `graph_create()`, `graph_is_directed()`, and `graph_is_labelled()` functions.
 *
 *This function verifies that the graph is created correctly. The parameter `g1` is initially empty or uninitialized.
 *
 *@param g1 The graph, initially empty or uninitialized.
 *
 *@throws assert() halts the test suite if the graph is not created successfully.
 */
void test_create_graph(Graph g1){
    assert(graph_is_directed(g1) == 1);
    assert(graph_is_labelled(g1) == 1);
}
/**
 *@brief Tests the `graph_add_edge()`, `graph_add_node()`, `graph_contains_edge()`, `graph_contains_node()`, and `graph_get_label()` functions.
 *
 *This function verifies that nodes and edges are correctly added to the graph.
 *
 *@param g1 The graph.
 *@param n1 Pointer to a node, initially not in the graph.
 *@param n2 Pointer to another node, initially not in the graph.
 *
 *@throws assert() halts the test suite if nodes or edges are not correctly added to the graph.
 */
void test_graph_add_node_and_edge(Graph g1, int* n1, int* n2){
    assert(graph_add_node(g1, n1) == 1);
    assert(graph_add_node(g1, n2) == 1);
    assert(graph_contains_node(g1, n1) == 1);
    assert(graph_contains_node(g1, n2) == 1);
    char label[] = "arco";
    assert(graph_add_edge(g1, n1, n2, label) == 1);
    assert(graph_contains_edge(g1, n1, n2) == 1);
    assert(strcmp((char*)graph_get_label(g1, n1, n2), label) == 0);
}
/**
 *@brief Tests the `graph_get_nodes()` and `graph_num_nodes()` functions.
 *
 *This function verifies that the nodes in the graph and their count are correctly retrieved.
 *
 *@param g1 The graph.
 *@param n1 Pointer to a node.
 *@param n2 Pointer to another node.
 *
 *@throws assert() halts the test suite if the nodes in the graph and their count are not correctly retrieved.
 */
void test_graph_get_nodes_and_num(Graph g1, int* n1, int* n2){
    void** nodes = graph_get_nodes(g1);
    int num_nodes = graph_num_nodes(g1);
    assert(num_nodes == 2);
    int found_n1 = 0, found_n2 = 0;
    for (int i = 0; i < num_nodes; i++) {
        if (*(int*)nodes[i] == *n1) found_n1 = 1;
        if (*(int*)nodes[i] == *n2) found_n2 = 1;
    }
    free(nodes);
    assert(found_n1 == 1 && found_n2 == 1);
}
/**
 *@brief Tests the `graph_get_neighbours()` and `graph_num_neighbours()` functions.
 *
 *This function verifies that the neighbors of a node in the graph and their count are correctly retrieved.
 *
 *@param g1 The graph.
 *@param n1 Pointer to a node.
 *@param n2 Pointer to the neighbor node of `n1`.
 *
 *@throws assert() halts the test suite if the neighbors of the node and their count are not correctly retrieved.
 */
void test_graph_get_neighbours_and_num(Graph g1, int* n1, int* n2){
    void** neighbours = graph_get_neighbours(g1, n1);
    int num_neighbours = graph_num_neighbours(g1, n1);
    assert(num_neighbours == 1);
    assert(*(int*)neighbours[0] == *n2);
    free(neighbours);
}
/**
 *@brief Tests the `graph_remove_edge()`, `graph_remove_node()`, `graph_contains_edge()`, and `graph_contains_node()` functions.
 *
 *This function verifies that nodes and edges are correctly removed.
 *
 *@param g1 The graph.
 *@param n1 Pointer to a node.
 *@param n2 Pointer to another node.
 *
 *@throws assert() halts the test suite if nodes or edges are not correctly removed.
 */
void test_graph_remove_node_and_edges(Graph g1, int* n1, int* n2){
    assert(graph_remove_edge(g1, n1, n2) == 1);
    assert(graph_contains_edge(g1, n1, n2) == 0);
    assert(graph_remove_node(g1, n1) == 1);
    assert(graph_contains_node(g1, n1) == 0);
}
