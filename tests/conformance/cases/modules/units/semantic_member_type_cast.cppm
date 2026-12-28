export module semantic_member_type_cast;
export template<class T> struct X {
  using Q = T;
  int f() { return static_cast<Q>(42); }
};
