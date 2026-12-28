export module semantic_outer_bad_size;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  template<class V>
  static int f(V v)
    requires Count<sizeof(T)>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(Count<4> && true)
  {
    return 42;
  }
};
