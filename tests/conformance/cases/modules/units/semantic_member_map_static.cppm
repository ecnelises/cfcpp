export module semantic_member_map_static;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  static int f(int v)
    requires A<Q>
  {
    return 1;
  }
  static int f(int v)
    requires(A<T> && true)
  {
    return 42;
  }
};
