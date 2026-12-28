export module semantic_projected_abbreviated;
export template<int N> struct X {
  static constexpr auto v = [](auto x, auto y) { return x + y; };
};
