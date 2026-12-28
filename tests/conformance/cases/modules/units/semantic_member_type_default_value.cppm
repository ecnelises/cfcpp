export module semantic_member_type_default_value;
export template<class T> struct X {
  using Q = T;
  template<int N = sizeof(Q)> T f() { return N + 38; }
};
