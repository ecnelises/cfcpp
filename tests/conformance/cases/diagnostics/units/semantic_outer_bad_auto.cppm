export module semantic_outer_bad_auto;
export template<class T>
concept A = sizeof(T) > 0;
export template<auto N>
concept Number = N > 0;
export template<auto N> struct X {
  template<class V>
  int f(V v) const
    requires Number<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Number<4> && true)
  {
    return 42;
  }
};
