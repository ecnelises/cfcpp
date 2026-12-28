export module semantic_member_map_static_template;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  template<class V>
  static int f(V v)
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(A<T> && true)
  {
    return 42;
  }
};
