#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ull unsigned long long

#include "helper.h"
#include "neural_network.h"

int main()
{
  srand(time(NULL));
  neural_net* nn = malloc(sizeof(*nn));
  
  init_network(nn, 2, 2, 2);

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
    
    for(int i=0; i < nn->outputs; i++)
    {
        printf("%lf ", guess->data[i]);
    }
    fflush(stdout);
  
  return 0;
}
