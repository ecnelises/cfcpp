export module semantic_class_binding_body_call;
export template<class T> struct X {
  int f() { return X::seed(); }
  static int seed() { return 42; }
};
