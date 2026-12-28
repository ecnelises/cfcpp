export module semantic_selected_ctor_nested;
constexpr int step(int x) { return x + 2; }
template<class T> constexpr int apply(T x) { return step(x); }
export struct A {
  int x;
  constexpr A(int n) : x(apply(n)) {}
};
