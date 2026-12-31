export module semantic_part_nonzero_base:core;

export struct L {
  int left;
};
export struct Base {
  int n;
};
export struct D : L, Base {};
export D obj{{11}, {42}};
export int get(const Base &b = obj);
