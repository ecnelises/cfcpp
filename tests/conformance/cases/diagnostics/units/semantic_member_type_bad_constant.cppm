export module semantic_member_type_bad_constant;
export template<class T> struct X {
  using Q = T;
  static constexpr Q a = 20, b = 22;
};
