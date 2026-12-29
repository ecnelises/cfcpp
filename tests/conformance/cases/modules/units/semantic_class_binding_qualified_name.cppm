export module semantic_class_binding_qualified_name;
export template<class T> struct X {
  static constexpr int x = 42;
  int f(T x, int k = X::x) { return k; }
};
