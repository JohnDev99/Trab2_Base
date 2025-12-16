//
// Algoritmos e Estruturas de Dados --- 2025/2026
//
// Joaquim Madeira - Nov 2025
//
// GraphDominatingSets - Computing Vertex Dominating Sets for UNDIRECTED graphs
//

// Student Name : Bohdan Popov
// Student Number : 121169
// Student Name :
// Student Number :

/*** COMPLETE THE GraphIsDominatingSet FUNCTION ***/
/*** COMPLETE THE GraphMinDominatingSet FUNCTION ***/
/*** COMPLETE THE GraphMinWeightDominatingSet FUNCTION ***/

#include "GraphDominatingSets.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "IndicesSet.h"
#include "instrumentation.h"

//
// TO BE COMPLETED
//
// Check if the given set is a dominating set for the graph
// Return 1 if true, or 0 otherwise
//
// A dominating set is a set of graph vertices such that every other
// graph vertex not in the set is adjacent to a graph vertex in the set
//
int GraphIsDominatingSet(const Graph* g, IndicesSet* vertSet) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);
  assert(IndicesSetIsEmpty(vertSet) == 0);

  IndicesSet* vertices = GraphGetSetVertices(g);// get the set of vertices of given graph

  int v = IndicesSetGetFirstElem(vertices);// get the first vertex of set of vertices
  while(v!=-1){//when set is valid
    if(!IndicesSetContains(vertSet, (uint16_t)v)){// checks if vertset doesn't have the vertex v

      IndicesSet* adj = GraphGetSetAdjacentsTo(g, (unsigned int)v);// get the set of adjacent vertices of given graph 

      IndicesSetIntersection(adj, vertSet);//get the intersection of adjacent vertices and vertSet

      if(IndicesSetIsEmpty(adj)){// check the otherwise case
        IndicesSetDestroy(&adj);
        IndicesSetDestroy(&vertices);
        return 0;//returns 0 if the given set is not a dominating set for the graph
      }

      IndicesSetDestroy(&adj);//free memory of adjacent set
    }

    v = IndicesSetGetNextElem(vertices);//move pointer to the next vertice
  }
  IndicesSetDestroy(&vertices);//free memory of vertices

  return 1; //returns 1 if the given set is a dominating set for the graph 
}

//
// TO BE COMPLETED
//
// Compute a MIN VERTEX DOMINATING SET of the graph
// using an EXHAUSTIVE SEARCH approach
// Return the/a dominating set
//
IndicesSet* GraphComputeMinDominatingSet(const Graph* g) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);

  uint16_t range = GraphGetVertexRange(g);// the vertex range of given graph
  // Change this according to your algorithm
  IndicesSet* result = IndicesSetCreateEmpty(range);// initializing of empty set with size = range

  IndicesSet* best_case = NULL;// initializing of best (smalest) dominating set found so far
  uint16_t best_size = range +1;//initializing to an impossible value so the first valid solution
                                //is always smaller and becomes the current best size


  while(IndicesSetNextSubset(result)){// exhaustive search
    if(!IndicesSetIsEmpty(result) && GraphIsDominatingSet(g, result)){ //checks if this set is dominating and minus all empty subsets

      uint16_t size = IndicesSetGetNumElems(result); // initializing the size of current dominating set

      if(size < best_size){ //checks if this size is the best size
        if(best_case != NULL){// free memory from previous best case
          IndicesSetDestroy(&best_case);
        }

        best_case = IndicesSetCreateCopy(result);// attribute the new value of best case 
        best_size = size; //restore the min size
      }
    }
  }
  IndicesSetDestroy(&result); // free memory of made set

  return best_case; //return the dominating set
}

//
// TO BE COMPLETED
//
// Compute a MIN WEIGHT VERTEX DOMINATING SET of the graph
// using an EXHAUSTIVE SEARCH approach
// Return the dominating set
//
IndicesSet* GraphComputeMinWeightDominatingSet(const Graph* g) {
  assert(g != NULL);
  assert(GraphIsDigraph(g) == 0);

  uint16_t range = GraphGetVertexRange(g);// the vertex range of given graph
  // Change this according to your algorithm
  IndicesSet* result = IndicesSetCreateEmpty(range);// initializing of empty set with size = range

  IndicesSet* best_case = NULL;// initializing of best (smalest) dominating set found so far
  double best_weight = __DBL_MAX__; // initializing the best weight with impossible large number


  double* weights = GraphComputeVertexWeights(g); // all weights of vertex of input graph

  while(IndicesSetNextSubset(result)){// exhaustive search
    if(!GraphIsDominatingSet(g, result)){//skip if current subset is not dominating set
      continue;
    }
    double current_weight = 0; // initializing the current weight

    for(uint16_t i = 0; i<range; i++){ //loop to take every vertex in range
      if(IndicesSetContains(result, i)){ // checks if vertex is in current subset
        current_weight += weights[i]; // adding the weight to current
      }
    }
  if(current_weight < best_weight){// checks if the current is the best
    best_weight = current_weight; //restore the best weight

    if(best_case != NULL){
      IndicesSetDestroy(&best_case);//free memory previous best case
    }

    best_case = IndicesSetCreateCopy(result);// copy current subset as new best
  }
}
  IndicesSetDestroy(&result);//free candidate set
  free(weights);//free weights array
  return best_case; // Return minimal weight dominating set
}

