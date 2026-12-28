export module semantic_member_map_alias_size;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires Count<sizeof(Q)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<sizeof(T)> && true)
  {
    return 42;
  }
};
