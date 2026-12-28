export module semantic_member_map_cast;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  using Q = T;
  int f(int v) const
    requires Count<static_cast<Q>(1)>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<static_cast<T>(1)> && true)
  {
    return 42;
  }
};
