#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ull unsigned long long

#include "helper.h"
#include "neural_network.h"

typedef struct foward_prop_data_struct
{
  long long* data;
  ull size;
}fp_data;

fp_data* forward_prop(neural_net* n, fp_data* input)
{
  if(n->inputs != input->size)
    {
      fprintf(stderr, "input data is of different size than input layer.\n");
      return NULL;
    }

  //n->nodes = malloc(sizeof(*(n->nodes)*n->size);
  
  for(ull i=0; i < n->inputs; i++)
    {
      //printf("%f\n", n->nodes[i].bias);
      n->nodes[i].out = input->data[i];
    }
}

int main()
{
  srand(time(NULL));
  neural_net* nn = malloc(sizeof(*nn));
  
  init_network(nn, 4, 8, 2);

  fp_data* test_data = malloc(sizeof(fp_data));
  fp_data* guess;
  test_data->data = malloc(sizeof(long long)*nn->inputs);
  test_data->size = nn->inputs;

  for(int i=0; i < test_data->size; i++)
    {
      test_data->data[i] = rand_val()*10;
    }
  
  guess = forward_prop(nn, test_data);
  if(guess == NULL)
    return 1;
  
  return 0;
}
