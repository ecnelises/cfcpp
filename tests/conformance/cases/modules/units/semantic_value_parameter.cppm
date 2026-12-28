export module semantic_value_parameter;
export template<class T, T N> struct Number {
  static constexpr T value = N;
};
