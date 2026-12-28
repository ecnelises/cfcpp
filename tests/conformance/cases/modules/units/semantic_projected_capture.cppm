export module semantic_projected_capture;
export template<int N> struct X {
  static constexpr auto v = [m = N]<class V>(V x) { return V(m) + x; };
};
