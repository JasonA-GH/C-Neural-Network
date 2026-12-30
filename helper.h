double rand_val()
{
  return (double)rand()/RAND_MAX;
}
double relu(double x)
{
    return x < 0 ? 0 : x;
}
