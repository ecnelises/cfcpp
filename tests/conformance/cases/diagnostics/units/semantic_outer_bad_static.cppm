export module semantic_outer_bad_static;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  template<class V>
  static int f(V v)
    requires A<T>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(A<int> && true)
  {
    return 42;
  }
};
