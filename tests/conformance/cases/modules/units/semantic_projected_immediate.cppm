export module semantic_projected_immediate;
export template<int N> struct X {
  static constexpr auto v = []<class V>(V x) { return V(N) + x; }(38);
};
