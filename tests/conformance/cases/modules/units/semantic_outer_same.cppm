export module semantic_outer_same;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct X {
  int f(int v) const
    requires A<T>
  {
    return 1;
  }
  int f(int v) const
    requires(A<T> && true)
  {
    return 42;
  }
};
