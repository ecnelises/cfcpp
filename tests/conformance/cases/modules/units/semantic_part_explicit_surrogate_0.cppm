export module semantic_part_explicit_surrogate:core;

export int plus(int n) { return n + 2; }
export struct Base {
  using Fn = int (*)(int);
  explicit operator Fn() const { return plus; }
};
