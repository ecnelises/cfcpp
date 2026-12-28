export module semantic_qualified_address;
export template<int N> struct Number {
  static constexpr int value = N;
};
export template<int N> constexpr auto pointer() { return &Number<N>::value; }
