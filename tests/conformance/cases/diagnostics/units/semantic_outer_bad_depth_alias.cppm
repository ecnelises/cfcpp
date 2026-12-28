export module semantic_outer_bad_depth_alias;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> using Id = T;
export template<class T> struct X {
  template<class V>
  int f(V v) const
    requires A<Id<T>>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<Id<V>> && true)
  {
    return 42;
  }
};
