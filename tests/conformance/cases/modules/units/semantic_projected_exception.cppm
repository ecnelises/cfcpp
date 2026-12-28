export module semantic_projected_exception;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) noexcept(sizeof(U) == 4) {
    return x;
  };
};
