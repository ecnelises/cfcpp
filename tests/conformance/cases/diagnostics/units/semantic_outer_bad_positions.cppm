export module semantic_outer_bad_positions;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T, class U> struct X {
  int f(int v) const
    requires A<T>
  {
    return 1;
  }
  int f(int v) const
    requires(A<U> && true)
  {
    return 42;
  }
};
