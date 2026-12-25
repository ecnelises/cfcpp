export module semantic_default_args;

export enum class Mode { Fast = 2, Slow = 5 };
export int g_bias = 10;
export int bias_fn() { return g_bias + 2; }

export struct Pair {
  int a;
  int b;
};

export int add_defaults(int x, int y = 10, int z = g_bias, int w = bias_fn()) {
  return x + y + z + w;
}

export int pair_sum(Pair p = {20, 22}) { return p.a + p.b; }
export int mode_val(Mode m = Mode::Fast) { return int(m); }

export struct Calc {
  int base = 1;
  int compute(int a, int b = bias_fn()) const;
};

int Calc::compute(int a, int b) const { return base + a + b; }
