export module semantic_member_map_alias_query;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<class T>
concept Kind = Count<sizeof(T)>;
export template<class T> struct X {
  using Q = T;
  int f(int v) const
    requires Count<sizeof(Q)>
  {
    return 1;
  }
  int f(int v) const
    requires(Kind<T> && true)
  {
    return 42;
  }
};
