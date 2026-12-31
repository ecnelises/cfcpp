export module semantic_part_overload;
export import :core;

export struct B : A {
  int operator()(int) const { return 42; }
};
