export module semantic_class_binding_hide_namespace;
inline constexpr int seed = 12;
export template<class T> struct X {
  int f(int k = seed) { return k; }
  static constexpr T seed = 42;
};
