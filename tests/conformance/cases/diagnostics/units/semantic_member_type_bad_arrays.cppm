export module semantic_member_type_bad_arrays;
export template<class T> struct X {
  using Q = T[2];
  Q a, b;
};
