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
      
      
      ull next_layer_size = n->hiddens;
      if(i >= n->size - n->outputs)
      {
          next_layer_size = 1;
      }
    else if(i >= n->inputs)
        {
            next_layer_size = n->outputs;
        }
      n->nodes[i].out = malloc(sizeof(double)*next_layer_size);
      for(ull j=0; j < next_layer_size; j++)
      {
          n->nodes[i].out[j] = rand_val();
      }
    }

}

typedef struct foward_prop_data_struct
{
  double* data;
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
  
  for(ull i=0; i < n->inputs; i++)//from inputs
    {
      //printf("%f\n", n->nodes[i].bias);
      for(ull j=n->inputs; j < n->inputs+n->hiddens; j++)//to hiddens
      {
          //take in input data
          //and propagate through weights and add bias
          // -- Basically 2 steps in 1, we take in the data and then push it through the weights and put it in the next nodes val
        n->nodes[j].val = n->nodes[i].out[j] * input->data[i] + n->nodes[i].bias;
        printf("ins -> hid | n->nodes[%d].val: %lf = %lf\n", j, n->nodes[j].val, n->nodes[i].out[j] * input->data[i] + n->nodes[i].bias);
      }
    }
    
    for(ull i=n->inputs; i < n->inputs+n->hiddens; i++)//from hiddens
    {
      for(ull j=n->inputs+n->hiddens; j < n->size; j++)//to
      {
        n->nodes[j].val = relu(n->nodes[i].out[j] * n->nodes[i].val + n->nodes[i].bias);
        printf("hid -> out | n->nodes[%d].val: %lf = %lf\n", j, n->nodes[j].val, n->nodes[i].out[j] * n->nodes[i].val + n->nodes[i].bias);
      }
    }
    
    fp_data* output = malloc(sizeof(fp_data));
    output->data = malloc(sizeof(long long)*n->outputs);
    ull index = 0;
    
    for(ull i=n->size-n->outputs; i < n->size; i++)
    {
        //printf("%d %lf\n", i, n->nodes[i].val);
        output->data[index] = n->nodes[i].val;
        index++;
    }
    printf("output vals: %lf %lf\n", output->data[0], output->data[1]);
    
    return output;
}
