export module semantic_bound_argument;
export template<class T, T N> struct Tag {
  static constexpr T value = N;
};
export using A = Tag<int, 40>;
export using B = Tag<unsigned, 2>;
