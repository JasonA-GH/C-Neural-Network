typedef struct node_struct
{
  double bias;
  double out;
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
  node* nodes = malloc(sizeof(*nodes)*n->size);

  for(ull i=0; i < n->size; i++)
    
    {
      nodes[i].bias = rand_val();
      /*if(i == n->inputs)
	printf("HIDDEN:\n");
      else if(i == n->inputs+n->hiddens)
	printf("OUTPUTS:\n");
	printf("%lf\n", nodes[i].bias);*/
    }

  n->nodes = nodes;
}
