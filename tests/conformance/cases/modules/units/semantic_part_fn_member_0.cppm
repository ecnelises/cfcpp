export module semantic_part_fn_member:core;

export int f() { return 42; }
export struct Entry {
  int (*read)() = f;
};
