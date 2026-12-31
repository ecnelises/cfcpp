export module semantic_part_over_base;
export import :core;

export struct B : A {
  int operator()(void *) const { return 0; }
};
