export module semantic_member_map_scalar;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  using Q = int;
  int f(int v) const
    requires Count<alignof(Q)>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<alignof(int)> && true)
  {
    return 42;
  }
};
