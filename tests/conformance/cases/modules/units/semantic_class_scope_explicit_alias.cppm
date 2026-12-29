export module semantic_class_scope_explicit_alias;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  int a;
  explicit(S::ok) X(int n) : a(n) {}
};
