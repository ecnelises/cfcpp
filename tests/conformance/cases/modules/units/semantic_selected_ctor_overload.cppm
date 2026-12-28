export module semantic_selected_ctor_overload;
constexpr int step(int x) { return x + 2; }
constexpr int step(short x) { return x + 1; }
export struct A {
  int x;
  constexpr A(int i) : x(step(i)) {}
};
