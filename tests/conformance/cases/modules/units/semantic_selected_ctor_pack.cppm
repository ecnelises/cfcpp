export module semantic_selected_ctor_pack;
template<int... V> constexpr int sum(int n) { return (V + ... + n); }
export struct A {
  int x;
  constexpr A(int n) : x(sum<1, 2>(n)) {}
};
