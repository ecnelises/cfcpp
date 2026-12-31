export module semantic_part_ptr_member:core;

export int n = 41;
export struct Entry {
  int *v = &n;
};
