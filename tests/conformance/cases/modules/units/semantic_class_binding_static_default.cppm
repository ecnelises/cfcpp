export module semantic_class_binding_static_default;
export template<class T> struct X {
  static int f(int k = seed) { return k; }
  static constexpr int seed = 42;
};
