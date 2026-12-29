export module semantic_class_binding_method_combined;
export template<class T> struct X {
  template<class U> int f(U x, int k = seed + sizeof(x)) { return k; }
  static constexpr int seed = 38;
};
