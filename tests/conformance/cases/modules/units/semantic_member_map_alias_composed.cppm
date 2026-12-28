export module semantic_member_map_alias_composed;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = const T;
  using R = Q *;
  template<class V>
  int f(V v) const
    requires A<R>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<const T *> && true)
  {
    return 42;
  }
};
