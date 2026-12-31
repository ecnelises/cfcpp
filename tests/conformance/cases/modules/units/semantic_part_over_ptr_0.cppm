export module semantic_part_over_ptr:core;

export int get(int) { return 1; }
export int get() { return 42; }
export int call(int (*f)() = &get);
