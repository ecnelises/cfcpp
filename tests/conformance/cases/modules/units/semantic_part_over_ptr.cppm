export module semantic_part_over_ptr;
export import :core;

export int call(int (*f)()) { return f(); }
