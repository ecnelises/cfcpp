export module semantic_class_scope_explicit_ctor;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  int a;
  explicit(ok) X(int n) : a(n) {}
};
