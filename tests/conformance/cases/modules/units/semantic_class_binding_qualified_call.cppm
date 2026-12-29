export module semantic_class_binding_qualified_call;
export template<class T> struct X {
  int f(int k = X::seed()) { return k; }
  static int seed() { return 42; }
};
