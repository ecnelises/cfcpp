export module semantic_projected_mixed_heads;
export template<int N> struct X {
  static constexpr auto v = [](auto x) {
    return [x]<class V>(V n) { return V(x) + n; };
  };
};
