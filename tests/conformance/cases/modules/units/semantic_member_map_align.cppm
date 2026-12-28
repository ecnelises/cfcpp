export module semantic_member_map_align;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  using Q = T;
  int f(int v) const
    requires Count<alignof(Q)>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<alignof(T)> && true)
  {
    return 42;
  }
};
