export module semantic_class_scope_alias_using;
export template<class T> struct X {
  using P = T;
  static constexpr int V = 42;
  using U = typename X::P;
  U u;
  int f() const { return u; }
};
