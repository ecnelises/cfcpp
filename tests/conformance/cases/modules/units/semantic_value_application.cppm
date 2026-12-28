export module semantic_value_application;
export template<class T, T N> struct Tag {
  static constexpr int value = N;
};
export template<class U> using Answer = Tag<U, 42>;
