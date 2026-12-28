export module semantic_outer_bad_constant_positions;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<int N, int M> struct X {
  template<class V>
  int f(V v) const
    requires Count<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<M> && true)
  {
    return 42;
  }
};
