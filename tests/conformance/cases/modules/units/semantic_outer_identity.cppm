export module semantic_outer_identity;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> using Id = T;
export template<class T> struct X {
  template<class V>
  static int f(V v)
    requires A<Id<T>>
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
