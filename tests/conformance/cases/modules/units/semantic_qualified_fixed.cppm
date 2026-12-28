export module semantic_qualified_fixed;
export template<int N> struct Number {
  static constexpr int value = N;
};
export template<int N> constexpr int count() { return Number<N + 2>::value; }
