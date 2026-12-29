export module semantic_class_scope_field_chain;
export template<class T> struct X {
  using P = T;
  using S = X;
  static constexpr int V = 42;
  typename X::S::P m = X::S::V;
  int f() const { return m; }
};
