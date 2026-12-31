export module semantic_part_default_fn;
export import :core;

export int plus(int a = 2, int (*f)()) { return a + f(); }
