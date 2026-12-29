export module semantic_class_binding_constructor_call;
export template<class T> struct X {
  T v;
  X(int k = seed()) : v(k) {}
  static int seed() { return 42; }
};
