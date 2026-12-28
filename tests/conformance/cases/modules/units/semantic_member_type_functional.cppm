export module semantic_member_type_functional;
export template<class T> struct X {
  using Q = T;
  int f() { return Q(42); }
};
