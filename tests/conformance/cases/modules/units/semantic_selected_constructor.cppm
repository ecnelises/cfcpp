export module semantic_selected_constructor;
template<class T> constexpr int plus(T n) { return int(n) + 2; }
export struct Result {
  int n;
  constexpr Result(int i) : n(plus(i)) {}
};
