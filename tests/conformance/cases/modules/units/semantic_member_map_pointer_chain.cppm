export module semantic_member_map_pointer_chain;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  using P = Q *;
  using R = P;
  int f(int v) const
    requires A<R>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T *> && true)
  {
    return 42;
  }
};
