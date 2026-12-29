export module semantic_class_binding_later_cast;
export template<class T> struct X {
  int f(int k = static_cast<T>(seed)) { return k; }
  static constexpr int seed = 42;
};
