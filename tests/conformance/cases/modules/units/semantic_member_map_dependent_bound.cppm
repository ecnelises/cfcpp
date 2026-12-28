export module semantic_member_map_dependent_bound;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T, int N> struct X {
  using Q = T[N];
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T[N]> && true)
  {
    return 42;
  }
};
