export module semantic_part_inherited:core;

export using Fn = int (*)(int);
export int step(int x) { return x + 1; }
export struct Base {
  operator Fn() const { return step; }
};
