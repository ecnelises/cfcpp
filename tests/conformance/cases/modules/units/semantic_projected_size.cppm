export module semantic_projected_size;
export template<int N> struct X {
  static constexpr auto v = []<class U>(U x) { return sizeof(U) + 38; };
};
