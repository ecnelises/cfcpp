export module part_defaults_inline;
export import :core;

export int fn(int x = 40, int y) { return x + y; }
export inline int proxy() { return fn(); }
