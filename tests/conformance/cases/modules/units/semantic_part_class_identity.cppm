export module semantic_part_class_identity;
export import :core;

export struct S {
  int value;
};
S x{42};
S *address() { return &x; }
