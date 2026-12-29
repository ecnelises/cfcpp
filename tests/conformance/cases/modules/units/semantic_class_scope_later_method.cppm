export module semantic_class_scope_later_method;
export template<class T> struct X {
  using S = X;
  int f() const noexcept(ok) { return 0; }
  static constexpr bool ok = sizeof(T) == 4;
};
