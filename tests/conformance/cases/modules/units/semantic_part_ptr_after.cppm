export module semantic_part_ptr_after;
export import :core;

export int get(int x = 2, int *p = &n) { return x + *p; }
