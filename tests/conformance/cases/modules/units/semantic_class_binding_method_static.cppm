export module semantic_class_binding_method_static;
export template<class T> struct X {
  template<class U> int f(U x, int k = seed) { return k; }
  static constexpr int seed = 42;
};
