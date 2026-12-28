export module semantic_member_type_bound;
export template<class T> struct X {
  using Q = T;
  T a[sizeof(Q)];
};
