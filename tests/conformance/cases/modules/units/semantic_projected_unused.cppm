export module semantic_projected_unused;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) -> U { return U(N) + x; };
};
