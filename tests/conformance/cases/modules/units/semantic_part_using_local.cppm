export module semantic_part_using_local;
export import :core;

export int f(int x, int y) { return x + y; }
export using N::f;
