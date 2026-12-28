export module semantic_member_type_bad_template;
export template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v)
    requires(sizeof(Q) == sizeof(V))
  {
    return 42;
  }
};
