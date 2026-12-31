export module semantic_part_ptr_to_field:core;

export struct Entry {
  int i;
  int v;
};
export Entry e{7, 42};
export int read(int *p = &e.v);
