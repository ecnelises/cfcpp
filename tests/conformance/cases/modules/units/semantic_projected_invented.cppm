export module semantic_projected_invented;
export template<int N> struct X {
  static constexpr auto v = [](auto x) { return sizeof(decltype(x)) + 38; };
};
