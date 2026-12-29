export module semantic_class_binding_constructor;
export template<class T> struct X {
  T v;
  X(int x = seed) : v(x) {}
  static constexpr int seed = 42;
};
