export module semantic_member_type_fixed_cast;
export template<class T> struct X {
  using Q = unsigned;
  int f() { return static_cast<Q>(42); }
};
