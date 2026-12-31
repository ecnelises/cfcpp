export module semantic_part_using_in_default;
export import :core;

using N::f;
export int foo(int i = f(40)) { return i; }
