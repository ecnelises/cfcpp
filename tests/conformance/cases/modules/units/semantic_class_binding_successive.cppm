export module semantic_class_binding_successive;
export template<class T> struct X {
  int f(int k = seed, int x = sizeof(k)) { return k + x; }
  static constexpr T seed = 38;
};
