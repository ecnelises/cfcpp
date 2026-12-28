export module semantic_projected_bad_named_call;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr auto op = []<class U>(U x) { return U(4) + x; };
  static constexpr int V = op(2);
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
