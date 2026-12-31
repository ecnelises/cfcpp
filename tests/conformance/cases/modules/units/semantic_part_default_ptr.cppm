export module semantic_part_default_ptr;
export import :core;

export int plus(int a = 2, int *p) { return a + *p; }
