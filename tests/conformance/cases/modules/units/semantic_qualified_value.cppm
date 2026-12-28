export module semantic_qualified_value;
export template<int N> struct Tag {
  static constexpr int n = N;
};
export template<int... V> constexpr int sum() { return (0 + ... + Tag<V>::n); }
