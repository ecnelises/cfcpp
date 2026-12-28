export module semantic_member_type_assert;
export template<class T> struct X {
  using Q = T;
  static_assert(sizeof(Q) == 4);
  int f() { return 42; }
};
