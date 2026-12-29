export module semantic_class_binding_call_argument;
export template<class T> struct X {
  int f(int k = seed(40)) { return k; }
  static int seed(int x) { return x + 2; }
};
