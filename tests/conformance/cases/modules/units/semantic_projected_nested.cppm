export module semantic_projected_nested;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) {
    return [x]<class V>(V n) { return V(x) + n; };
  };
};
