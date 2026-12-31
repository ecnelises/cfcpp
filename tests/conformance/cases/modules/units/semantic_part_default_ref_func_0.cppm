export module semantic_part_default_ref_func:core;

export int foo() { return 42; }
export int run(int (&f)() = foo);
