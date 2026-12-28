export module semantic_projected_cast;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) { return U(x); };
};
