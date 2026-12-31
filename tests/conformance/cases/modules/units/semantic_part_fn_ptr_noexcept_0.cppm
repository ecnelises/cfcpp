export module semantic_part_fn_ptr_noexcept:core;

export int f() noexcept { return 42; }
export int call(int (*p)() = f);
