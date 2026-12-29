export module semantic_class_scope_hidden_static;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  int f(int V) const { return X::V + V; }
};
