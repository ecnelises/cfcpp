export module semantic_member_type_initializer;
export template<class T> struct X {
  using Q = T;
  T n = sizeof(Q) + 38;
};
