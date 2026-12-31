export module semantic_part_default_fn:core;

export int get() { return 40; }
export int plus(int, int (*f)() = get);
