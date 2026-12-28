export module semantic_member_type_lookup;
export struct Base {
  static constexpr int n = 42;
};
export template<class T> struct X {
  using Q = T;
  int f() { return Q::n; }
};
