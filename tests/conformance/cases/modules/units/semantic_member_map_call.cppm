export module semantic_member_map_call;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  using Q = T;
  int operator()(int v)
    requires A<Q>
  {
    return 1;
  }
  int operator()(int v)
    requires(A<T> && true)
  {
    return 42;
  }
};
