export module semantic_projected_bad_inline_call;
export template<int V>
concept Count = V > 0;
export template<int N> struct X {
  static constexpr int V = []<class U>(U x) { return U(4) + x; }(2);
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
