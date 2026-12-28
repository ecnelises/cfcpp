export module semantic_member_map_alias_nested;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> using Id = T;
export template<class T> struct X {
  using Q = Id<T>;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T> && true)
  {
    return 42;
  }
};
