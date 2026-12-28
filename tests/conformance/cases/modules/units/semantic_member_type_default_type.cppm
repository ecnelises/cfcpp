export module semantic_member_type_default_type;
export template<class T> struct X {
  using Q = T;
  template<class V = Q> V f() { return 42; }
};
