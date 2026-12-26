export module semantic_constexpr_funcs;

export struct Pair {
  int x;
  int y;
};

export constexpr int offset = 2;
export constexpr int add(int a, int b) { return a + b; }
export constexpr int twice_plus(int x) { return add(x, x) + offset; }
export consteval int compile_only(int x) { return x * 3; }
export inline int runtime_inline(int x) { return x + offset; }
export constexpr Pair make_pair(int a, int b) { return {a, b}; }
export constexpr long widen(int a) { return a; }

export int from_provider(int x) { return runtime_inline(x); }
