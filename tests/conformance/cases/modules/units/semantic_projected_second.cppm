export module semantic_projected_second;
export template<int N> struct X {
  static constexpr auto v = []<class T, class U>(T x, U y) -> U {
    return U(x) + y;
  };
};
