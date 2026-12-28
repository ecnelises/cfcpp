export module semantic_member_type_bad_qualified;
export template<class T> struct X {
  using Q = T;
  using R = Q *;
  using S = R const;
  S a, b;
};
