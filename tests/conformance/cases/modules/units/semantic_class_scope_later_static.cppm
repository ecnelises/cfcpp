export module semantic_class_scope_later_static;
export template<class T> struct X {
  using S = X;
  static int f() noexcept(X::ok) { return 0; }
  static constexpr bool ok = sizeof(T) == 4;
};
