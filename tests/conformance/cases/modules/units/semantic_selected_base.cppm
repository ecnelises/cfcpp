export module semantic_selected_base;
template<class T> constexpr int step(T x) { return int(x) + 2; }
export struct Base {
  int n;
  constexpr Base(int x) : n(x) {}
};
export struct A : Base {
  constexpr A(int n) : Base(step(n)) {}
};
