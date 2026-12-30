typedef struct node_struct
{
  double bias;
  double* out;
  double val;
}node;

typedef struct neural_network_struct
{
  ull inputs;
  ull hiddens;
  ull outputs;

  ull size;
  
  node* nodes;//inputs -> hiddens -> outputs
}neural_net;

ull node_count(neural_net* n)
{
  return n->inputs + n->hiddens + n->outputs;
}

void init_network(neural_net* n, ull ins, ull hids, ull outs)
{
  n->inputs  = ins;
  n->hiddens = hids;
  n->outputs = outs;

  n->size = node_count(n);
  n->nodes = malloc(sizeof(*n->nodes)*n->size);

  for(ull i=0; i < n->size; i++)
    
    {
    //fprintf(stderr, "%d\n", i);
      n->nodes[i].bias = rand_val();
      n->nodes[i].val = 0;
      
      ull next_layer = 0; //Start at end of inputs and count until end of hiddens
      ull next_layer_size = n->inputs;

      if(i >= n->inputs && i < n->inputs+n->hiddens)
      {
        next_layer = n->inputs;
        next_layer_size = n->outputs;
      }
      else if(i >= n->inputs+n->hiddens)
      {
        next_layer = n->hiddens;
        next_layer_size = 1;
      }
      fprintf(stderr, "allocating nodes[%d].out size of(%d)\n", i, next_layer_size);
      n->nodes[i].out = malloc(sizeof(double)*next_layer_size);
      
      for(ull j=next_layer; j < next_layer+next_layer_size; j++)
      {
          //fprintf(stderr, "%d %d | %d %d %d\n", next_layer, next_layer_size, i, j, n->nodes[i]);
          n->nodes[i].out[j] = rand_val();
          //fprintf(stderr, "%d %d | %d %d\n", next_layer, next_layer_size, i, j);
      }
      /*if(i == n->inputs)
	printf("HIDDEN:\n");
      else if(i == n->inputs+n->hiddens)
	printf("OUTPUTS:\n");
	printf("%lf\n", nodes[i].bias);*/
    }

}
