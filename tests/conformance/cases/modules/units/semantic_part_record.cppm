export module semantic_part_record;
export import :core;

export struct S {
  int n;
};
export int use(S s) { return s.n + 2; }
