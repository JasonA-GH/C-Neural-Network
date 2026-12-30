typedef struct node_struct
{
  double bias;
  double out;
}node;

typedef struct neural_network_struct
{
  int inputs;
  int hiddens;
  int outputs;

  node* nodes;//inputs -> hiddens -> outputs
}neural_net;

ull node_count(neural_net* n)
{
  return n->inputs + n->hiddens + n->outputs;
}
