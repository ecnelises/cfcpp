export module semantic_member_map_chain_argument;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct Box {};
export template<class T> struct X {
  using R = T;
  using Q = Box<R>;
  int f(int v) const
    requires A<Q>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Box<T>> && true)
  {
    return 42;
  }
};
