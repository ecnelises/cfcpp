export module semantic_member_map_bad_alias_position;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T, class U> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<U> && true)
  {
    return 42;
  }
};
