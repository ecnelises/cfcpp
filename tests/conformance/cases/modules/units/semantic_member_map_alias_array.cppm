export module semantic_member_map_alias_array;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T[2];
  int f(int v) const
    requires A<T[2]>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Q> && true)
  {
    return 42;
  }
};
