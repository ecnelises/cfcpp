export module semantic_member_type_conversion;
export template<class T> struct X {
  using Q = T;
  operator Q() const { return 42; }
};
