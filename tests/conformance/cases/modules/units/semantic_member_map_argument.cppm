export module semantic_member_map_argument;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct Box {};
export template<class T> struct X {
  using Q = T;
  int f(int v) const
    requires A<Box<Q>>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Box<T>> && true)
  {
    return 42;
  }
};
