export module semantic_member_map_alias_forward;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept Via = A<T>;
export template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Via<Q> && true)
  {
    return 42;
  }
};
