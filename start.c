#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ull unsigned long long

#include "neural_network.h"

double rand_val()
{
  return (double)rand()/RAND_MAX;
}

void init_network(neural_net* n)
{
  ull size = node_count(n);
  node* nodes = malloc(sizeof(node)*size);
  for(ull i=0; i < size; i++)
    {
      nodes[i].bias = rand_val();
      n->nodes[i] = nodes[i];
    }
}

int main()
{
  srand(time(NULL));
  neural_net* nn = malloc(sizeof(neural_net));

  init_network(nn);
  
  return 0;
}
