export module semantic_class_binding_call;
export template<class T> struct X {
  int f(int k = seed()) { return k; }
  static int seed() { return 42; }
};
