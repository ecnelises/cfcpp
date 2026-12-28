export module semantic_projected_bad_multi_call;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr auto op = []<class T, class U>(T x, U y) {
    return U(x) + y;
  };
  static constexpr int V = op(N, 2);
  int f() const
    requires Count<V>
  {
    return 1;
  }
  int f() const
    requires(Count<6> && true)
  {
    return 42;
  }
};
