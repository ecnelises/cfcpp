export module semantic_part_over_base:core;

export int f(int n) { return n + 2; }
export struct A {
  using Fn = int (*)(int);
  operator Fn() const { return f; }
};
