export module semantic_outer_bad_wrapped;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct Box {};
export template<class T> struct X {
  int f(int v) const
    requires A<Box<T>>
  {
    return 1;
  }
  int f(int v) const
    requires(A<Box<int>> && true)
  {
    return 42;
  }
};
