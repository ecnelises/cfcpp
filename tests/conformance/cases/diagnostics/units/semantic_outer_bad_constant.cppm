export module semantic_outer_bad_constant;
export template<class T>
concept A = sizeof(T) > 0;
export template<int N>
concept Count = N > 0;
export template<int N> struct X {
  int f(int v) const
    requires Count<N>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<4> && true)
  {
    return 42;
  }
};
