export module semantic_class_scope_explicit_alias_reject;
export template<class T> struct X {
  using S = X;
  static constexpr bool ok = sizeof(T) == 4;
  explicit(S::ok) operator int() const { return 42; }
};
