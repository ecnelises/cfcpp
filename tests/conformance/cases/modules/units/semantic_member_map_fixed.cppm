export module semantic_member_map_fixed;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = int;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<int> && true)
  {
    return 42;
  }
};
