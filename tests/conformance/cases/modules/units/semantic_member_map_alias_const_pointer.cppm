export module semantic_member_map_alias_const_pointer;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T *;
  int f(int v) const
    requires A<T *const>
  {
    return 1;
  }
  int f(int v) const
    requires(A<const Q> && true)
  {
    return 42;
  }
};
