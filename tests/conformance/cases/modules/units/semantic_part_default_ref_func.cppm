export module semantic_part_default_ref_func;
export import :core;

export int run(int (&f)()) { return f(); }
