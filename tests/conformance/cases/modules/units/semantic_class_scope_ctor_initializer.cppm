export module semantic_class_scope_ctor_initializer;
export template<class T> struct X {
  static constexpr int V = 42;
  int i;
  X() : i(X::V) {}
};
