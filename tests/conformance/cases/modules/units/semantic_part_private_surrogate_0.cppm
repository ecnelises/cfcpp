export module semantic_part_private_surrogate:core;

export int plus(int n) { return n + 2; }
export struct Base {
  using Fn = int (*)(int);

private:
  operator Fn() const { return plus; }
};
