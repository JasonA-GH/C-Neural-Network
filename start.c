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
      for(ull j=n->inputs-1; j < n->hiddens; j++)
      {
          //take in input data
          //and propagate through weights and add bias
          // -- Basically 2 steps in 1, we take in the data and then push it through the weights and put it in the next nodes val
        n->nodes[j].val = n->nodes[i].out[j] * input->data[i] + n->nodes[i].bias;
      }
    }
    
    for(ull i=n->inputs-1; i < n->inputs+n->hiddens; i++)
    {
      for(ull j=n->inputs+n->hiddens-1; j < n->hiddens+n->outputs; j++)
      {
        n->nodes[j].val = n->nodes[i].out[j] * n->nodes[i].val + n->nodes[i].bias;
      }
    }
    
    fp_data* output = malloc(sizeof(fp_data));
    output->data = malloc(sizeof(long long)*n->outputs);
    ull index = 0;
    
    for(ull i=n->size-n->outputs-1; i < n->size; i++)
    {
        output->data[index] = n->nodes[i].val;
        index++;
    }
    
    return output;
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
