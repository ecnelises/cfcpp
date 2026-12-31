export module semantic_part_fn_ptr_noexcept;
export import :core;

export int call(int (*p)()) { return p(); }
