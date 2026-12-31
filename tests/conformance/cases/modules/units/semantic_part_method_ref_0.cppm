export module semantic_part_method_ref:core;

export int n = 41;
export struct Item {
  int inc(int &x = n);
};
