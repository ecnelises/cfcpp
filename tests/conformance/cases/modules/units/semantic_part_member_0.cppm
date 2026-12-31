export module semantic_part_member:core;

export struct Op {
  int apply(int, int = 2) const;
  int apply(double) const { return 0; }
};
