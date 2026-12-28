export module semantic_projected_result;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) -> U {
    return static_cast<U>(N) + x;
  };
};
