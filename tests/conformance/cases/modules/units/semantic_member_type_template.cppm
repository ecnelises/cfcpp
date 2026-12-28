export module semantic_member_type_template;
export template<class T> struct X {
  using Q = T;
  template<class V> Q f(V v) { return v; }
};
