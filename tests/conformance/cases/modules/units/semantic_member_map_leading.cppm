export module semantic_member_map_leading;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  template<class V>
    requires A<Q>
  int f(V v) const {
    return 1;
  }
  template<class V>
    requires(A<T> && true)
  int f(V v) const {
    return 42;
  }
};
