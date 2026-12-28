export module semantic_member_type_bad_explicit;
export template<class T> struct X {
  using Q = T;
  T n;
  explicit(sizeof(Q) == 4) X(Q v) : n(v) {}
};
