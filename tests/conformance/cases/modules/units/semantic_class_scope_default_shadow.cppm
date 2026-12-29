export module semantic_class_scope_default_shadow;
export template<class T> struct X {
  static constexpr int value = 42;
  template<int N = X::value> static int f(int value) { return N + value; }
};
