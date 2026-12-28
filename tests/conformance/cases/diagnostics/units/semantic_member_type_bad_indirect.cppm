export module semantic_member_type_bad_indirect;
export template<class T> struct X {
  using Q = T *;
  Q f(Q x) { return x; }
};
