export module semantic_member_map_trailing;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<T> && true)
  {
    return 42;
  }
};
