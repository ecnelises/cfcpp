export module nonconst_aggregate_init;

export int g_val = 10;
export int compute(int x) { return x + g_val; }

export struct Pair {
  int first;
  int second;
};

export struct RuntimeAgg {
  int x = 12;
  int arr[3] = {x, g_val, compute(x)};
  Pair p = {this->x + 1, compute(g_val)};
  int partial[3] = {g_val, x};
};
