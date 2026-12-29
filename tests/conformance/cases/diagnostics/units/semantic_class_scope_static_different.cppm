export module semantic_class_scope_static_different;
export template<int U>
concept A = (U > 0);
export template<int N, int M> struct X {
  static constexpr int V = N;
  static constexpr int W = M;
  using S = X;
  int f() const
    requires A<X<N, M>::V>
  {
    return 1;
  }
  int f() const
    requires(A<W> && true)
  {
    return 42;
  }
};
