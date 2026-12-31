export module semantic_part_dual_surrogate:core;

export int plus(int n) { return n + 2; }
export struct A {
  using Fn = int (*)(int);
  operator Fn() const { return plus; }
};
export struct B {
  using Fn = int (*)(int);
  operator Fn() const { return plus; }
};
