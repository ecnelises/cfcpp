export module semantic_part_using_in_template;
export import :core;

using N::f;
export template <class T> int foo(T n) { return f(n); }
