export module semantic_part_using_in_constraint;
export import :core;

using N::f;
export template <class T>
  requires requires(T x) { f(x); }
int g(T x) {
  return f(x);
}
