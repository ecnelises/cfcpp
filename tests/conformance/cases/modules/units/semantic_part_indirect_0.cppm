export module semantic_part_indirect:core;

export int f(int n) { return n + 2; }
export struct Base {
  using Fn = int (*)(int);
  operator Fn() const { return f; }
};
export struct Parent : Base {};
