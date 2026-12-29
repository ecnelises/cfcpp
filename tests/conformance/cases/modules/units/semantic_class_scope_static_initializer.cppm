export module semantic_class_scope_static_initializer;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  static constexpr int M = X::V;
  int f() const { return M; }
};
