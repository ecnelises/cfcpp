export module semantic_class_binding_body_alias;
export template<class T> struct X {
  int f() { return R::seed(); }
  using R = X;
  static int seed() { return 42; }
};
