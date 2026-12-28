export module semantic_outer_bad_depth;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<V> && true)
  {
    return 42;
  }
};
